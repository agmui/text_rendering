//
// Created by agmui on 2/10/26.
//

#include "ray_bezier_intersection.h"

#include <math.h>


#define EPSOLON 0.00001

float len_squared(point a, point b) {
    float l1 = fabsf(a.x - b.x);
    float l2 = fabsf(a.y - b.y);
    return l1 * l1 + l2 * l2;
}

inline static point quadratic_equiation(const float a, const float b, const float c) {
    point ans = {NAN, NAN};
    if (fabsf(a) < EPSOLON) {
        // straight line case
        if (b != 0) ans.x = -c / b;
    } else {
        const float discriminant = b * b - 4 * a * c;
        if (discriminant > -EPSOLON) {
            // two solutions
            const float res = sqrtf(fmaxf(0, discriminant));
            const float a2 = 2 * a;
            ans.x = (-b + res) / a2;
            ans.y = (-b - res) / a2;
        }
    }
    return ans;
}

point bezier_intersect(const float p0, const float p1, const float p2, const point ray) {
    const float a = p0 - 2 * p1 + p2;
    const float b = 2 * (p1 - p0);
    const float c = p0;
    const point solutions = quadratic_equiation(a, b, c - ray.y);
    return solutions;
}


bool pixel_in_glyf(const glyf_t *glyf, const float x, const float y, float *closest_intersection) {
    int num_intersections = 0;
    // float coverage = 0;
    const glyf_table_t glyf_table = glyf->glyf_table;
    for (int contour_index = 0; contour_index < glyf_table.numberOfContours; ++contour_index) {
        const int cord_start = (contour_index == 0) ? 0 : glyf->endPtsOfContours[contour_index - 1] + 1;
        const int end_index = glyf->endPtsOfContours[contour_index] + 1;
        const int num_points = end_index - cord_start;
        for (int curve_index = 0; curve_index < num_points; curve_index += 2) {
            const point start = glyf->points[cord_start + curve_index];
            const point control = glyf->points[cord_start + curve_index + 1];
            const point end = glyf->points[((curve_index + 2) % num_points) + cord_start];

            // check if curve segment is going downwards
            // assumed to be monotonic, i.e. strictly increasing or decreasing on y axis
            const bool is_down_curve = start.y > end.y;

            //skip curve if all the points are above/below the ray
            if (start.x < x && control.x < x && end.x < x) continue;
            if (is_down_curve) {
                if (start.y <= y && control.y <= y && end.y < y) continue;
                if (start.y >= y && control.y >= y && end.y > y) continue;
            } else {
                if (start.y < y && control.y <= y && end.y <= y) continue;
                if (start.y > y && control.y >= y && end.y >= y) continue;
            }

            const point ray = {x, y};

            const point a = {start.x - 2 * control.x + end.x, start.y - 2 * control.y + end.y};
            const point b = {2 * (control.x - start.x), 2 * (control.y - start.y)};
            const point c = start;
            const point res = quadratic_equiation(a.y, b.y, c.y - ray.y);
            const float bez_point0 = a.x * res.x * res.x + b.x * res.x + c.x;
            const float bez_point1 = a.x * res.y * res.y + b.x * res.y + c.x;


            // Test if roots are on the curve segtment with small tolerance
            const bool valid0 = 0 - EPSOLON <= res.x && res.x <= 1 + EPSOLON && bez_point0 > ray.x;
            const bool valid1 = 0 - EPSOLON <= res.y && res.y <= 1 + EPSOLON && bez_point1 > ray.x;

            //Note: this is a hack to fix the case if the ray hits the peak of the quadratic and gets counted twice
            num_intersections += ((is_down_curve * 2) - 1) * (valid0 || valid1);
            if (valid0) *closest_intersection = min(bez_point0-ray.x, *closest_intersection);
            if (valid1) *closest_intersection = min(bez_point1-ray.x, *closest_intersection);

            // contious antialising trick
            // point intersect0 = bezier_curve(start, control, end, clamp(res.x, 1, 0));
            // point intersect1 = bezier_curve(start, control, end, clamp(res.y, 1, 0));
            // int sign = is_down_curve ? 1 : -1;
            // if (valid0) coverage += sign * clamp(0.5 + intersect0.x / pixel_size, 1, 0);
            // if (valid1) coverage += sign * clamp(0.5 + intersect1.x / pixel_size, 1, 0);
        }
    }


    return num_intersections > 0;
    // return clamp(coverage, 1, 0);
}

struct curv_check_args {
    glyf_t *glyf;
    int cord_start;
    int curve_index;
    int x;
    int y;
};

//TODO: change glyf_id_start/end to take in unicode range
void *output_texture(const ttf_font *f, float font_size, texture_params_t *texture_params,
                     size_t *buff_height, size_t *buff_width, bool grayscale) {
    const uint16_t glyf_id_start = texture_params->glyf_id_start;
    const uint16_t glyf_id_end = texture_params->glyf_id_end;
    const int num_glyfs = glyf_id_end - glyf_id_start;
    const int glyfs_per_row = ceil(sqrtf(num_glyfs));
    // pre calcuating buffer size
    const float scale = font_size / (float) f->head.unitsPerEm; // TODO: idk try cache the 1/ upm

    int height = 0;
    int width = 0;
    texture_params->offset_mapping = malloc(num_glyfs * sizeof(rect));
    for (int glyf_id = glyf_id_start, tallest_glyf = 0, row_width = 0; glyf_id < glyf_id_end; ++glyf_id) {
        const glyf_t *glyf = &f->glyf_table[glyf_id];
        int glyf_height = ceilf((glyf->glyf_table.yMax - glyf->glyf_table.yMin) * scale);
        int glyf_width = ceilf((glyf->glyf_table.xMax - glyf->glyf_table.xMin) * scale);
        texture_params->offset_mapping[glyf_id - glyf_id_start] = (rect){row_width, height, glyf_width, glyf_height};
        tallest_glyf = max(tallest_glyf, glyf_height);
        row_width += glyf_width;
        if ((glyf_id + 1) % glyfs_per_row == 0 || glyf_id + 1 == glyf_id_end) {
            height += tallest_glyf;
            tallest_glyf = 0;
            width = max(row_width, width);
            row_width = 0;
        }
    }
    *buff_height = height;
    *buff_width = width;
    uint8_t *output_buff = calloc(height * width, grayscale ? sizeof(uint8_t) : sizeof(rgb));
    if (output_buff == NULL) {
        fprintf(stderr, "malloc error");
        return NULL;
    }

    // writing to buffer
    int global_offset = 0;
    int tallest_glyf = 0;
    int x_acc = 0;
    const float pixel_size = 1 / scale;
    const float subpixel_dist = pixel_size / 6;
    for (int glyf_id = glyf_id_start; glyf_id < glyf_id_end; ++glyf_id) {
        glyf_t *glyf = &f->glyf_table[glyf_id];
        const int glyf_height = ceilf((glyf->glyf_table.yMax - glyf->glyf_table.yMin) * scale);
        const int glyf_width = ceilf((glyf->glyf_table.xMax - glyf->glyf_table.xMin) * scale);
        float y = glyf->glyf_table.yMin;
        for (int cord_y = 0; cord_y < glyf_height; y += pixel_size, ++cord_y) {
            float x = glyf->glyf_table.xMin;
            for (int cord_x = 0; cord_x < glyf_width; x += pixel_size, ++cord_x) {
                rgb aa; // anti aliasing
                float closest_intersection = glyf->glyf_table.xMax;
                aa.r = (pixel_in_glyf(glyf, x + subpixel_dist, y + subpixel_dist, &closest_intersection) +
                        pixel_in_glyf(glyf, x + subpixel_dist, y + 3 * subpixel_dist, &closest_intersection) +
                        pixel_in_glyf(glyf, x + subpixel_dist, y + 5 * subpixel_dist, &closest_intersection));
                aa.g = (pixel_in_glyf(glyf, x + 3 * subpixel_dist, y + subpixel_dist, &closest_intersection) +
                        pixel_in_glyf(glyf, x + 3 * subpixel_dist, y + 2 * subpixel_dist, &closest_intersection) +
                        pixel_in_glyf(glyf, x + 3 * subpixel_dist, y + 3 * subpixel_dist, &closest_intersection));
                aa.b = (pixel_in_glyf(glyf, x + 5 * subpixel_dist, y + subpixel_dist, &closest_intersection) +
                        pixel_in_glyf(glyf, x + 5 * subpixel_dist, y + 2 * subpixel_dist, &closest_intersection) +
                        pixel_in_glyf(glyf, x + 5 * subpixel_dist, y + 3 * subpixel_dist, &closest_intersection));
                const int sum = aa.r + aa.g + aa.b;
                int offset;
                if (sum > 0) {
                    offset = global_offset + (glyf_height - cord_y - 1) * width + cord_x;
                    assert(offset < height * width);
                    if (grayscale) {
                        output_buff[offset] = sum * 255 / 9;
                    } else {
                        aa.r *= 255 / 3;
                        aa.g *= 255 / 3;
                        aa.b *= 255 / 3;
                        ((rgb *) output_buff)[offset] = aa;
                    }
                }
                // skip pixels if the next closest intersection is further than a pixel
                if (pixel_size + EPSOLON < closest_intersection && closest_intersection < glyf->glyf_table.xMax && (
                        sum == 0 || sum == 9)) {
                    int skip_size = floorf(closest_intersection / pixel_size);
                    if (sum == 9) {
                        if (grayscale) {
                            memset(output_buff + offset, 0xff, skip_size);
                        } else {
                            memset(((rgb *) output_buff) + offset, 0xff, skip_size * 3);
                        }
                    }
                    skip_size--; // -1 is because the loop has a ++
                    cord_x += skip_size;
                    x += skip_size * pixel_size;
                }
            }
        }
        tallest_glyf = max(tallest_glyf, glyf_height);
        global_offset += glyf_width;
        x_acc += glyf_width;
        if ((glyf_id + 1) % glyfs_per_row == 0) {
            global_offset += width - x_acc;
            global_offset += (tallest_glyf - 1) * width;
            x_acc = 0;
            tallest_glyf = 0;
        }
    }
    return output_buff;
}


rgb *output_texture_rgb(const ttf_font *f, float font_size, texture_params_t *texture_params, size_t *buff_width,
                        size_t *buff_height) {
    return output_texture(f, font_size, texture_params, buff_height, buff_width, false);
}


uint8_t *output_texture_gray(const ttf_font *f, float font_size, texture_params_t *texture_params, size_t *buff_width,
                             size_t *buff_height) {
    return output_texture(f, font_size, texture_params, buff_height, buff_width, true);
}
