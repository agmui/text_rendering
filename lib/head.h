//
// Created by agmui on 1/27/26.
//

#ifndef TEXT_RENDERING_HEAD_H
#define TEXT_RENDERING_HEAD_H

#include "table_def.h"
#include <assert.h>
#include <string.h>

typedef struct __attribute__((__packed__)) head_table {
    Fixed version; //0x00010000 if (version 1.0)
    Fixed fontRevision; //set by font manufacturer
    uint32_t checkSumAdjustment;
    //To compute: set it to 0, calculate the checksum for the 'head' table and put it in the table directory, sum the entire font as a uint32_t, then store 0xB1B0AFBA - sum. (The checksum for the 'head' table will be wrong as a result. That is OK; do not reset it.)
    uint32_t magicNumber; //	set to 0x5F0F3CF5
    //    bit 0 - y value of 0 specifies baseline
    //    bit 1 - x position of left most black bit is LSB
    //    bit 2 - scaled point size and actual point size will differ (i.e. 24 point glyph differs from 12 point glyph scaled by factor of 2)
    //    bit 3 - use integer scaling instead of fractional
    //    bit 4 - (used by the Microsoft implementation of the TrueType scaler)
    //    bit 5 - This bit should be set in fonts that are intended to e laid out vertically, and in which the glyphs have been drawn such that an x-coordinate of 0 corresponds to the desired vertical baseline.
    //    bit 6 - This bit must be set to zero.
    //    bit 7 - This bit should be set if the font requires layout for correct linguistic rendering (e.g. Arabic fonts).
    //    bit 8 - This bit should be set for an AAT font which has one or more metamorphosis effects designated as happening by default.
    //    bit 9 - This bit should be set if the font contains any strong right-to-left glyphs.
    //    bit 10 - This bit should be set if the font contains Indic-style rearrangement effects.
    //    bits 11-13 - Defined by Adobe.
    //    bit 14 - This bit should be set if the glyphs in the font are simply generic symbols for code point ranges, such as for a last resort font.
    uint16_t flags;
    uint16_t unitsPerEm; //range from 64 to 16384
    longDateTime created; //international date
    longDateTime modified; //international date
    FWord xMin; //for all glyph bounding boxes
    FWord yMin; //for all glyph bounding boxes
    FWord xMax; //for all glyph bounding boxes
    FWord yMax; //for all glyph bounding boxes
    //    bit 0 bold
    //    bit 1 italic
    //    bit 2 underline
    //    bit 3 outline
    //    bit 4 shadow
    //    bit 5 condensed (narrow)
    //    bit 6 extended
    uint16_t macStyle;
    uint16_t lowestRecPPEM; //smallest readable size in pixels
    //     0 Mixed directional glyphs
    //     1 Only strongly left to right glyphs
    //     2 Like 1 but also contains neutrals
    //    -1 Only strongly right to left glyphs
    //    -2 Like -1 but also contains neutrals
    int16_t fontDirectionHint;
    int16_t indexToLocFormat; //0 for short offsets, 1 for long
    int16_t glyphDataFormat; //0 for current format
} head_table_t;


head_table_t parse_head(table_metadata *metadata, FILE *ttf_file);

#endif //TEXT_RENDERING_HEAD_H
