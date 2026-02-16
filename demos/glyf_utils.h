//
// Created by agmui on 2/8/26.
//

#ifndef TEXT_RENDERING_GLYF_UTILS_H
#define TEXT_RENDERING_GLYF_UTILS_H

#include <math.h>

#include "lib/font.h"
#include "lib/rendering/ray_bezier_intersection.h"
#include <raylib.h>
#include <wchar.h>


#define BEZIER_NUM_SEGMENTS 20
#define DOT_SPACING 10

static inline void draw_glyf_texture(const Texture2D texture, uint16_t glyf_index,
                                     texture_params_t texture_params, const int x_offset, const int y_offset) {
    if (!(texture_params.glyf_id_start <= glyf_index && glyf_index <= texture_params.glyf_id_end)) {
        // glyf that is not loaded
        DrawText(TextFormat("%d not\n loaded", glyf_index), x_offset, y_offset - 16, 7, RED);
        return;
    }

    int texture_index = glyf_index - texture_params.glyf_id_start;

    float glyf_width = texture_params.offset_mapping[texture_index].width;
    float glyf_height = texture_params.offset_mapping[texture_index].height;

    // Source rectangle (part of the texture to use for drawing)
    Rectangle source_rec = {
        texture_params.offset_mapping[texture_index].x, texture_params.offset_mapping[texture_index].y,
        glyf_width, glyf_height
    };

    // Destination rectangle (screen rectangle where drawing part of texture)
    Rectangle dest_rec = {x_offset, y_offset - glyf_height, glyf_width, glyf_height};

    // Origin of the texture (rotation/scale point), it's relative to destination rectangle size
    Vector2 origin = {0, 0};
    DrawTexturePro(texture, source_rec, dest_rec, origin, 0, WHITE);
    // DrawTextureNPatch();// TODO: https://www.raylib.com/examples/textures/loader.html?name=textures_npatch_drawing
}

static inline void draw_codepoint_texture(const Texture2D texture, texture_params_t texture_params, ttf_font *font,
                                          wchar_t codepoint,
                                          const int x_offset, const int y_offset) {
    uint16_t glyf_index = font->cmap.glyph_map[codepoint];
    draw_glyf_texture(texture, glyf_index, texture_params, x_offset, y_offset);
}

// TODO: idk find proper line height:
// https://github.com/opentypejs/opentype.js/issues/163
// https://medium.com/@zkareemz/golden-ratio-62b3b6d4282a
constexpr float line_height = 1.45f;

//TODO: merge with draw_codepoints() function
void draw_codepoints_texture(const Texture2D texture, texture_params_t texture_params, ttf_font *f,
                             const wchar_t codepoints[], const size_t codepoint_len, const int x, const int y) {
    const float scale = (float) texture_params.font_size / (float) f->head.unitsPerEm; // TODO: idk try cache the 1/ upm
    int space_aw = get_glyf(f, ' ')->aw * scale; // TODO: idk put in better spot
    int x_offset = x;
    int y_offset = y;
    for (size_t i = 0; i < codepoint_len; ++i) {
        const wchar_t c = codepoints[i];
        uint16_t glyf_index = f->cmap.glyph_map[c];
        glyf_t *glyf = &(f->glyf_table[glyf_index]);
        switch (c) {
            case 0:
                break;
            case '\t': //TODO: check if tabe should equal 4 spaces
                x_offset += 4 * space_aw;
                break;
            case '\v':
                assert("NYI");
                break;
            case '\n':
                x_offset = x;
                // y_offset += (f->hhea.ascent - f->hhea.descent + f->hhea.lineGap) * scale;
                y_offset += line_height * texture_params.font_size;
                break;
            case '\r':
                break;
            case ' ':
                DrawCircle(x_offset + space_aw / 2, y_offset - (line_height * texture_params.font_size / 4),
                           2.5 * texture_params.font_size / 30,
                           DARKGRAY);
                x_offset += space_aw;
                break;
            default:
                draw_glyf_texture(texture, glyf_index, texture_params, x_offset,
                                  y_offset - glyf->glyf_table.yMin * scale);
                // subtracing the (y_offset- glyf->glyf_table.yMin * scale) spacing is a hack
                x_offset += glyf->aw * scale;
        }
    }
}

void draw_glyf_contours(const glyf_t *glyf, const float scale, const int x_offset, const int y_offset) {
    glyf_table_t glyf_table = glyf->glyf_table;
    for (int i = 0; i < glyf_table.numberOfContours; ++i) {
        const int end_index = glyf->endPtsOfContours[i] + 1;
        const int cord_start = (i == 0) ? 0 : glyf->endPtsOfContours[i - 1] + 1;

        for (int j = 0; j < end_index - cord_start; ++j) {
            if (j % 2 == 0) {
                const point start = glyf->points[cord_start + j];
                const point control = glyf->points[((j + 1) % (end_index - cord_start)) + cord_start];
                const point end = glyf->points[((j + 2) % (end_index - cord_start)) + cord_start];
                point bezier_points[BEZIER_NUM_SEGMENTS + 1];
                draw_bezier(start, control, end, BEZIER_NUM_SEGMENTS, bezier_points);
                for (int k = 0; k < BEZIER_NUM_SEGMENTS; ++k) {
                    DrawLine(bezier_points[k].x * scale + x_offset,
                             -bezier_points[k].y * scale + y_offset,
                             bezier_points[k + 1].x * scale + x_offset,
                             -bezier_points[k + 1].y * scale + y_offset,
                             MAGENTA);
                }
            }
        }
    }
}

void draw_glyf(const glyf_t *glyf, const float scale, const int x_offset, const int y_offset) {
    // int x = 271; // * scale + x_offset;
    // int y = -10; // * -scale + y_offset;
    //
    // Vector2 mouse_pos = GetMousePosition();
    // if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
    //     x = (mouse_pos.x);
    //     y = (mouse_pos.y);
    // }

    // if (pixel_in_glyf(glyf, (x - x_offset) / scale, (y - y_offset) / -scale, scale, x_offset, y_offset)) {
    //     DrawCircle(x, y, 5, WHITE);
    // } else {
    //     DrawCircle(x, y, 5, GRAY);
    // }
    // DrawText(TextFormat("%f, %f", (x - x_offset) / scale, (y - y_offset) / -scale), x, y - 20, 10, GREEN);

    // if (pixel_in_glyf(glyf, (float) x, (float) y, scale, x_offset, y_offset)) {
    //     DrawCircle(x * scale + x_offset, -y * scale + y_offset, 5, WHITE);
    // } else {
    //     DrawCircle(x * scale + x_offset, -y * scale + y_offset, 5, GRAY);
    // }
    // DrawText(TextFormat("%d, %d", x, y), x * scale + x_offset, -y * scale + y_offset - 20, 10, GREEN);


    for (int y = glyf->glyf_table.yMin; y < glyf->glyf_table.yMax; y += DOT_SPACING) {
        for (int x = glyf->glyf_table.xMin; x < glyf->glyf_table.xMax; x += DOT_SPACING) {
            float closest_intersection = glyf->glyf_table.xMax;
            bool hit = pixel_in_glyf(glyf, x, y, &closest_intersection);
            if (hit) {
                DrawCircle(x * scale + x_offset, -y * scale + y_offset, 1, WHITE);
            } else {
                // DrawCircle(x * scale + x_offset, -y * scale + y_offset, 1, GRAY);
            }
            // if (1.1 < closest_intersection && closest_intersection < glyf->glyf_table.xMax) {
            //     int skip_size = floorf(closest_intersection / 10) * 10;
            //     if (hit) {
            //         for (int i = 0; i < skip_size; i += DOT_SPACING) {
            //             DrawCircle((x + i) * scale + x_offset, -y * scale + y_offset, 1, WHITE);
            //         }
            //     }
            //     skip_size--; // -1 is because the loop has a ++
            //     x += skip_size;
            // }
        }
    }
    draw_glyf_contours(glyf, scale, x_offset, y_offset);
}

/**
 *
 * @param f font object
 * @param codepoint unicode codepoint to draw
 * @param font_size font size in px
 * @param x_offset glyf's bottem left x offset
 * @param y_offset glyf's bottem left y offset
 */
void draw_codepoint(ttf_font *f, const wchar_t codepoint, const float font_size, const int x_offset,
                    const int y_offset) {
    glyf_t *glyf = get_glyf(f, codepoint);
    const float scale = (float) font_size / (float) f->head.unitsPerEm; // TODO: idk try cache the 1/ upm
    draw_glyf(glyf, scale, x_offset, y_offset);
}

void draw_glyf_guides(ttf_font *f, const Font raylib_font, const wchar_t codepoint, const float font_size,
                      const int x_offset,
                      const int y_offset) {
    glyf_t *glyf = get_glyf(f, codepoint);
    const float scale = font_size / f->head.unitsPerEm;
    glyf_table_t glyf_table = glyf->glyf_table;
    const int num_flags = glyf->endPtsOfContours[glyf_table.numberOfContours - 1] + 1;
    int x = glyf_table.xMin * scale + x_offset;
    int width = glyf_table.xMax * scale + x_offset - x;
    int height = (glyf_table.yMax - glyf_table.yMin) * scale;
    int y = y_offset - height - glyf_table.yMin * scale;
    DrawRectangle(x - 1, y - 1, width + 2, height + 2, GRAY);
    DrawRectangle(x, y, width, height, BLACK);
    for (int i = 0; i < num_flags; ++i) {
        // jank circle moving code
        static int click_state = -1;
        Vector2 circle_center = {glyf->points[i].x * scale + x_offset, -glyf->points[i].y * scale + y_offset};
        float radius = 2 * 5 * scale;
        Vector2 mouse_pos = GetMousePosition();
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && CheckCollisionPointCircle(mouse_pos, circle_center, radius * 2))
            click_state = i;
        else if (IsMouseButtonUp(MOUSE_BUTTON_LEFT) && i == click_state)
            click_state = -1;
        if (click_state == i) {
            glyf->points[i].x = (mouse_pos.x - x_offset) / scale;
            glyf->points[i].y = -(mouse_pos.y - y_offset) / scale;
        }

        if (scale >= 0.2) {
            DrawCircleV(
                circle_center,
                radius / scale, RED //glyf->on_curve[i]?RED:BLUE
            );
            char buff[512];
            sprintf(buff, "%3.f,%3.f", glyf->points[i].x, glyf->points[i].y);
            DrawTextEx(raylib_font, buff,
                       (Vector2){glyf->points[i].x * scale + x_offset, -glyf->points[i].y * scale + y_offset},
                       14, 1, LIME);
            sprintf(buff, "%d", i);
            DrawTextEx(raylib_font, buff, (Vector2){
                           glyf->points[i].x * scale + x_offset - 7,
                           -glyf->points[i].y * scale + y_offset - 10
                       },
                       16, 1, YELLOW);
        }
    }
    draw_glyf(glyf, scale, x_offset, y_offset);
}


void draw_codepoints(ttf_font *f, const wchar_t codepoints[], const size_t codepoint_len, const int font_size,
                     const int x,
                     const int y) {
    const float scale = (float) font_size / (float) f->head.unitsPerEm; // TODO: idk try cache the 1/ upm
    int space_aw = get_glyf(f, ' ')->aw * scale; // TODO: idk put in better spot
    int x_offset = x;
    int y_offset = y;
    for (size_t i = 0; i < codepoint_len; ++i) {
        const wchar_t c = codepoints[i];
        const glyf_t *glyf = get_glyf(f, c);
        switch (c) {
            case 0:
                break;
            case '\t': //TODO: check if tabe should equal 4 spaces
                x_offset += 4 * space_aw;
                break;
            case '\v':
                assert("NYI");
                break;
            case '\n':
                x_offset = x;
                // y_offset += (f->hhea.ascent - f->hhea.descent + f->hhea.lineGap) * scale;
                y_offset += line_height * font_size;
                break;
            case '\r':
                break;
            case ' ':
                // DrawRectangle(x_offset, y_offset - (line_height * font_size / 2), space_aw - 2, 10, DARKGRAY);
                DrawCircle(x_offset + space_aw / 2, y_offset - (line_height * font_size / 4), 2.5 * font_size / 30,
                           DARKGRAY);
                x_offset += space_aw;
                break;
            default:
                draw_glyf(glyf, scale, x_offset, y_offset);
                x_offset += glyf->aw * scale;
        }
    }
}

//TODO:
// inline void draw_string(ttf_font *f, const char *s, const int font_size, const int x, const int y) {
// }

#endif //TEXT_RENDERING_GLYF_UTILS_H
