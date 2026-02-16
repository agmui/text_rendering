//
// Created by agmui on 1/28/26.
//

#include "glyf.h"
#include "font.h"
#include <malloc.h>
#include <assert.h>

bool *read_glyf(FILE *ttf_file, uint32_t glyf_table_start, uint32_t *loca, uint32_t glyf_index, glyf_t *output);

void free_single_glyf(glyf_t *single_glyf);


void parse_cords(const bool is_x, const glyf_t *output, bool *on_curve, const int num_flags,
                 const uint8_t flags[num_flags],
                 FILE *ttf_file) {
    int16_t prev = 0;
    for (int i = 0; i < num_flags; ++i) {
        const uint8_t flag = flags[i];
        const bool short_vec = is_x ? X_SHORT_VEC(flag) : Y_SHORT_VEC(flag);
        const bool short_sign = is_x ? X_SHORT_SIGN(flag) : Y_SHORT_SIGN(flag);
        if (short_vec) {
            const uint8_t num = fgetc(ttf_file);
            const int sign = short_sign * 2 - 1;
            prev += sign * num;
        } else {
            if (!short_sign) {
                int16_t num;
                fread(&num, sizeof num, 1, ttf_file);
                prev += swap_endianness_16(num);
            }
        }

        if (is_x) output->points[i].x = prev;
        else output->points[i].y = prev;

        on_curve[i] = ON_CURVE(flag);
    }
}

/**
 * Note: calls malloc
 */
bool *parse_single_glyf(glyf_table_t *glyf_table, glyf_t *output, FILE *ttf_file) {
    output->endPtsOfContours = malloc(glyf_table->numberOfContours * sizeof(uint16_t));
    //    printf("malloc: %p\n", output->endPtsOfContours);
    fread(output->endPtsOfContours, sizeof(uint16_t), glyf_table->numberOfContours, ttf_file);
    for (int i = 0; i < glyf_table->numberOfContours; ++i)
        output->endPtsOfContours[i] = swap_endianness_u16(output->endPtsOfContours[i]);


    uint16_t instructionLength;
    fread(&instructionLength, sizeof(uint16_t), 1, ttf_file);
    instructionLength = swap_endianness_u16(instructionLength);

    uint8_t instructions[instructionLength]; // = malloc(output->instructionLength * sizeof(uint8_t));
    fread(instructions, sizeof(uint8_t), instructionLength, ttf_file);

    const int num_flags = num_points(output);
    uint8_t flags[num_flags];

    for (int i = 0; i < num_flags; ++i) {
        uint8_t flag = fgetc(ttf_file);
        flags[i] = flag;
        if (REPEAT(flag)) {
            uint8_t repeat = fgetc(ttf_file);
            assert(repeat != 0xff && "repeat is to large");
            for (int j = 0; j < repeat; ++j) {
                i++;
                flags[i] = flag;
            }
        }
    }

    output->points = malloc(num_flags * sizeof(point));
    //    printf("malloc: %p\n", output->points);
    bool *on_curve = malloc(num_flags);
    parse_cords(true, output, on_curve, num_flags, flags, ttf_file);
    parse_cords(false, output, on_curve, num_flags, flags, ttf_file);
    return on_curve;
}

/**
 * Note: calls malloc
 */
bool *parse_compound_glyf(glyf_t *output, uint32_t glyf_table_start, uint32_t *loca, FILE *ttf_file) {
    output->endPtsOfContours = malloc(sizeof(uint16_t));
    output->points = malloc(sizeof(point));
    bool *on_curve = malloc(sizeof(bool));

    int index_offset = 0;
    int16_t contour_curr_size = 0;
    compound_glyf_t compound;
    do {
        fread(&compound, sizeof(uint16_t), 2, ttf_file);
        compound.flags = swap_endianness_u16(compound.flags);
        compound.glyphIndex = swap_endianness_u16(compound.glyphIndex);
        //            if (compound.glyphIndex==0) { //TODO: check if is empty glyf to avoid infinite recursion otherwise recurse
        //                return;
        //            }
        glyf_t child_glyf;
        //TODO: have read_glyf check if glyf is cached
        long curr_file_pos = ftell(ttf_file);
        bool *child_glyf_on_curve = read_glyf(ttf_file, glyf_table_start, loca, compound.glyphIndex, &child_glyf);
        fseek(ttf_file, curr_file_pos, SEEK_SET);

        if (compound.flags & ARG_1_AND_2_ARE_WORDS) {
            fread(&compound.argument1, sizeof(uint16_t), 2, ttf_file);
            compound.argument1 = swap_endianness_u16(compound.argument1);
            compound.argument2 = swap_endianness_u16(compound.argument2);
        } else {
            uint8_t tmp[2];
            fread(tmp, sizeof(uint8_t), 2, ttf_file);
            compound.argument1 = tmp[0];
            compound.argument2 = tmp[1];
        }
        float i_hat_x = 1, i_hat_y = 0;
        float j_hat_x = 0, j_hat_y = 1;
        if (compound.flags & WE_HAVE_A_SCALE) {
            fread(&compound.transform1, sizeof(compound.transform1), 1, ttf_file);
            compound.transform1.scale = swap_endianness_16(compound.transform1.scale);
            i_hat_x = compound.transform1.scale;
            j_hat_y = compound.transform1.scale;
        } else if (compound.flags & WE_HAVE_AN_X_AND_Y_SCALE) {
            fread(&compound.transform2, sizeof(compound.transform2), 1, ttf_file);
            i_hat_x = swap_endianness_16(compound.transform2.x_scale);
            j_hat_y = swap_endianness_16(compound.transform2.y_scale);
        } else if (compound.flags & WE_HAVE_A_TWO_BY_TWO) {
            fread(&compound.transform3, sizeof(compound.transform3), 1, ttf_file);
            i_hat_x = swap_endianness_16(compound.transform3.x_scale);
            i_hat_y = swap_endianness_16(compound.transform3.scale01);
            j_hat_x = swap_endianness_16(compound.transform3.scale10);
            j_hat_y = swap_endianness_16(compound.transform3.y_scale);
        }
        // --------------------------------------------------------------------------------------------------------

        int16_t num_new_contours = child_glyf.glyf_table.numberOfContours;
        int child_num_points = num_points(&child_glyf);
        output->endPtsOfContours = reallocarray(output->endPtsOfContours, contour_curr_size + num_new_contours,
                                                sizeof output->endPtsOfContours);
        output->points = reallocarray(output->points, index_offset + child_num_points, sizeof(point));
        assert(output->points && "reallocarr null");

        on_curve = reallocarray(on_curve, index_offset + child_num_points, sizeof(bool));

        int prev_size = contour_curr_size == 0 ? 0 : output->endPtsOfContours[contour_curr_size - 1] + 1;
        for (int i = 0; i < num_new_contours; ++i)
            output->endPtsOfContours[contour_curr_size + i] = child_glyf.endPtsOfContours[i] + prev_size;
        contour_curr_size += num_new_contours;


        for (int i = 0; i < child_num_points; ++i) {
            int16_t x = child_glyf.points[i].x;
            int16_t y = child_glyf.points[i].y;
            float new_x = i_hat_x * x + j_hat_x * y + compound.argument1; //TODO: check
            float new_y = i_hat_y * x + j_hat_y * y + compound.argument2;
            output->points[i + index_offset] = (point){new_x, new_y};
            on_curve[i + index_offset] = child_glyf_on_curve[i];
        }
        free_single_glyf(&child_glyf);
        free(child_glyf_on_curve);
        index_offset += child_num_points;

        output->glyf_table.numberOfContours = contour_curr_size;
    } while (compound.flags & MORE_COMPONENTS);
    if (compound.flags & WE_HAVE_INSTRUCTIONS) {
        uint16_t num_instr;
        fread(&num_instr, sizeof num_instr, 1, ttf_file);
        num_instr = swap_endianness_u16(num_instr);
        uint8_t instr[num_instr];
        fread(instr, sizeof instr, 1, ttf_file);
        //TODO:
    }

    return on_curve;
}


/**
 * Note: may return heap ptr
 */
bool *read_glyf(FILE *ttf_file, uint32_t glyf_table_start, uint32_t *loca, uint32_t glyf_index, glyf_t *output) {
    // uint32_t glyph_len = loca[glyf_index + 1] - loca[glyf_index]; //TODO: test

    glyf_table_t *glyf_table = &output->glyf_table;
    fseek(ttf_file, glyf_table_start + loca[glyf_index], SEEK_SET);
    fread(glyf_table, sizeof *glyf_table, 1, ttf_file);
    glyf_table->numberOfContours = swap_endianness_16(glyf_table->numberOfContours);
    glyf_table->xMin = swap_endianness_16(glyf_table->xMin);
    glyf_table->yMin = swap_endianness_16(glyf_table->yMin);
    glyf_table->xMax = swap_endianness_16(glyf_table->xMax);
    glyf_table->yMax = swap_endianness_16(glyf_table->yMax);
    if (glyf_table->numberOfContours == 0) return NULL; // skip this entry, null char
    assert((glyf_table->xMin < glyf_table->xMax) && (glyf_table->yMin < glyf_table->yMax) && "invalid glyf bounds");
    if (glyf_table->numberOfContours > 0) {
        //TODO: check if compound glyf has already inited this
        return parse_single_glyf(glyf_table, output, ttf_file);
    } else {
        return parse_compound_glyf(output, glyf_table_start, loca, ttf_file);
    }
}

static inline void add_implied_points(glyf_t *glyf, const bool *on_curve) {
    int num_addition_points = 0;
    int contour_index = 0;
    const int num_point = num_points(glyf);
    for (int i = 0; i < num_point; ++i) {
        if (glyf->endPtsOfContours[contour_index] == i) {
            // implied point for first and last point on contour
            int first_point_index = (contour_index == 0) ? 0 : glyf->endPtsOfContours[contour_index - 1] + 1;
            num_addition_points += (on_curve[i] == on_curve[first_point_index]);
            contour_index++;
        } else if (on_curve[i] == on_curve[i + 1]) {
            num_addition_points++;
        }
    }

    const int new_size = num_point + num_addition_points;

    int prev_flag_index = 0; //TODO: get better name
    contour_index = 0;
    glyf->points = reallocarray(glyf->points, new_size, sizeof(point));
    for (int i = 0, flag_index = 0; flag_index < num_point; ++i, ++flag_index) {
        if (glyf->endPtsOfContours[contour_index] == i) {
            // implied point for first and last point on contour
            int first_point_index = (contour_index == 0) ? 0 : glyf->endPtsOfContours[contour_index - 1] + 1;

            // actually check if contours first and last points are the same
            if (on_curve[flag_index] != on_curve[prev_flag_index]) {
                contour_index++;
                prev_flag_index = flag_index + 1;
                continue;
            }

            // add point if consecutive off_curve or on_curve
            point implied_point = lerp_point(glyf->points[i], glyf->points[first_point_index], 0.5f);

            //            printf("(%3.f %3.f), (%3.f %3.f): %3.f, %3.f\n", glyf->points[i].x, glyf->points[i].y,
            //                   glyf->points[first_point_index].x, glyf->points[first_point_index].y, implied_point.x,
            //                   implied_point.y);
            //            printf("--next--\n");
            if (flag_index + 1 != num_point)
                memmove(&glyf->points[i + 2], &glyf->points[i + 1], sizeof(point) * (num_point - flag_index - 1));
            glyf->points[i + 1] = implied_point;

            for (int j = contour_index; j < glyf->glyf_table.numberOfContours; ++j)
                glyf->endPtsOfContours[j]++;

            contour_index++;
            prev_flag_index = flag_index + 1;
            i++;
        } else if (on_curve[flag_index] ==
                   on_curve[(flag_index + 1) % num_point]) {
            // TODO: either merge with top or remove the mods
            // add point if consecutive off_curve or on_curve
            point implied_point = lerp_point(glyf->points[i],
                                             glyf->points[((i + 1) % (glyf->endPtsOfContours[contour_index] + 1))],
                                             0.5f);
            if (flag_index + 1 != num_point) //TODO: make top and bottom cleaner
                memmove(&glyf->points[i + 2], &glyf->points[i + 1], sizeof(point) * (num_point - flag_index - 1));
            glyf->points[i + 1] = implied_point;

            for (int j = contour_index; j < glyf->glyf_table.numberOfContours; ++j)
                glyf->endPtsOfContours[j]++;
            i++;
        }
    }
    assert(num_points(glyf) == new_size && "add_implied_points() error: did not add the correct number of points");
    //    return new_size;
}

void add_bearings(glyf_t *glyf, uint32_t glyf_id, hmtx_t *hmtx, uint16_t number_of_hor_metrics) {
    if (glyf_id < number_of_hor_metrics) {
        glyf->aw = hmtx->hMetrics[glyf_id].advanceWidth;
        glyf->lsb = hmtx->hMetrics[glyf_id].leftSideBearing;
    } else {
        glyf->aw = hmtx->hMetrics[number_of_hor_metrics - 1].advanceWidth;
        glyf->lsb = hmtx->leftSideBearing[glyf_id];
    }
    glyf->rsb = calculate_right_side_bearing(glyf->aw, glyf->lsb, glyf->glyf_table.xMax, glyf->glyf_table.xMin);
}

glyf_t *
parse_glyf(table_metadata *glyf_metadata, FILE *ttf_file, uint32_t *loca, const uint32_t num_glyf,
           hmtx_t *hmtx, uint16_t num_of_hor_metrics) {
    printf("--parse_glyf--\n");
    printf("num glyphs: %d\n", num_glyf);
    glyf_t *glyf_table = malloc(num_glyf * sizeof(glyf_t));
    for (uint32_t glyf_id = 0; glyf_id < num_glyf; ++glyf_id) {
        bool *on_curve = read_glyf(ttf_file, glyf_metadata->offset, loca, glyf_id, glyf_table + glyf_id);
        //TODO: do all these in a loop by itself and also free on_curve in a separate loop
        if (on_curve) {
            add_implied_points(glyf_table + glyf_id, on_curve);
            free(on_curve);
        }
        add_bearings(glyf_table + glyf_id, glyf_id, hmtx, num_of_hor_metrics);
    }
    return glyf_table;
}

void free_single_glyf(glyf_t *single_glyf) {
    free(single_glyf->endPtsOfContours);
    free(single_glyf->points);
}

void free_glyf(glyf_t *glyf_table, uint32_t num_glyf) {
    printf("--free_glyf--\n");
    for (uint32_t i = 0; i < num_glyf; ++i) {
        if (glyf_table[i].glyf_table.numberOfContours != 0) // skip this entry, null char
            free_single_glyf(glyf_table + i);
    }
    free(glyf_table);
}
