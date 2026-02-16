//
// Created by agmui on 2/7/26.
//

#ifndef TEXT_RENDERING_HHEA_H
#define TEXT_RENDERING_HHEA_H

#include "table_def.h"
#include "stdint.h"

typedef struct hhea {
    Fixed version; //0x00010000 (1.0)
    FWord ascent; //Distance from baseline of highest ascender
    FWord descent; //Distance from baseline of lowest descender
    FWord lineGap; //typographic line gap
    uFWord advanceWidthMax; //must be consistent with horizontal metrics
    FWord minLeftSideBearing; //must be consistent with horizontal metrics
    FWord minRightSideBearing; //must be consistent with horizontal metrics
    FWord xMaxExtent; //max(lsb + (xMax-xMin))
    int16_t caretSlopeRise; //used to calculate the slope of the caret (rise/run) set to 1 for vertical caret
    int16_t caretSlopeRun; //0 for vertical
    FWord caretOffset; //set value to 0 for non-slanted fonts
    int16_t reserved[4]; //set value to 0
    int16_t metricDataFormat; //0 for current format
    uint16_t numOfLongHorMetrics; //number of advance widths in metrics table
} hhea_t;

hhea_t parse_hhea(table_metadata *metadata, FILE *ttf_file);

#endif //TEXT_RENDERING_HHEA_H
