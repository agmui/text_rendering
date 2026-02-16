//
// Created by agmui on 2/7/26.
//

#ifndef TEXT_RENDERING_HMTX_H
#define TEXT_RENDERING_HMTX_H

#include <stdint.h>
#include "table_def.h"

typedef struct {
    uFWord advanceWidth; // Advance width, in font design units.
    FWord leftSideBearing; // Glyph left side bearing, in font design units.
} longHorMetric;

typedef struct {
    // Paired advance width and left side bearing values for each glyph. Records are indexed by glyphID.
    longHorMetric *hMetrics;
    FWord *leftSideBearing; // Left side bearings for glyph IDs greater than or equal to numberOfHMetrics.
    // uint8_t buff[];//TODO: to remove the invalid mem read warning
} hmtx_t; // horizontal metrics table

hmtx_t *parse_hmtx(table_metadata *metadata, FILE *ttf_file, uint16_t numOfLongHorMetrics, uint16_t num_glyphs);

void free_hmtx(hmtx_t *hmtx);

FWord calculate_right_side_bearing(uFWord advance_width, FWord left_side_bearing, FWord xMax, FWord xMin);

#endif //TEXT_RENDERING_HMTX_H
