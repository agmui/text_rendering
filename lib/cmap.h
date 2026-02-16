//
// Created by agmui on 1/28/26.
//

#ifndef TEXT_RENDERING_CMAP_H
#define TEXT_RENDERING_CMAP_H

#include "table_def.h"

#include <malloc.h>
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

typedef struct {
    uint16_t version; // version number
    uint16_t numSubtables; // number of encoding subtables
} cmap_header;

typedef enum platformID : uint16_t {
    Unicode = 0,
    /// used on old Macintosh, discouraged on new Macintosh
    Macintosh,
    /// deprecated / reserved
    ISO,
    Windows,
    Custom,
} platformID;

typedef enum unicode_encodingID : uint16_t {
    /// Unicode 1.0 semantics (deprecated)
    unicode_v1_0 = 0,
    /// Unicode 1.1 semantics (deprecated)
    unicode_v1_1,
    /// ISO/IEC 10646 semantics (deprecated)
    ISO_10646_1993,
    /// Unicode 2.0 or later semantics (BMP only)
    unicode_v2_0_BMP,
    /// Unicode 2.0 or later semantics, Unicode full repertoire (non-BMP characters allowed)
    unicode_v2_0_full,
    /// Unicode variation sequences for use with subtable format 14
    unicode_variation_sequences,
    /// Unicode full repertoire for use with subtable format 13
    /// The Unicode platform's platform-specific ID 6 was intended to mark a 'cmap' subtable as one used by a last resort font.
    /// This is not required by any Apple platform.
    last_resort
} unicode_encodingID;

// use of ISO encodingID is deprecated
typedef enum ISO_encodingID : uint16_t {
    ascii_7bit = 0, ISO_10646, ISO_8859_1
} ISO_encodingID;

typedef enum windows_encodingID : uint16_t {
    Symbol = 0,
    Unicode_BMP,
    ShiftJIS,
    PRC,
    Big5,
    Wansung,
    Johab,
    Reserved_ID7,
    Reserved_ID8,
    Reserved_ID9,
    Unicode_full_repertoire
} windows_encodingID;

typedef struct cmap_encoding_subtable {
    platformID platformID; // uint16 Platform identifier
    union {
        unicode_encodingID unicode;
        ISO_encodingID iso_deprecated;
        windows_encodingID windows;
    } encodingID; // uint16 Platform-specific encoding identifier
    uint32_t offset; // Offset of the mapping table
} cmap_encoding_subtable;

typedef enum cmap_format : uint16_t {
    FORMAT_0 = 0,
    FORMAT_2 = 2,
    FORMAT_4 = 4,
    FORMAT_6 = 6,
    FORMAT_8 = 8,
    FORMAT_10 = 10,
    FORMAT_12 = 12,
    FORMAT_13 = 13,
    FORMAT_14 = 14
} cmap_format;


//format 4
typedef struct format4 {
    cmap_format format; //Format number is set to 4
    uint16_t length; //Length of subtable in bytes
    uint16_t language; //Language code (see above)
    uint16_t segCountX2; //2 * segCount
    uint16_t searchRange; //2 * (2**FLOOR(log2(segCount)))
    uint16_t entrySelector; //log2(searchRange/2)
    uint16_t rangeShift; //(2 * segCount) - searchRange
    uint16_t *endCode; //[segCount]; //Ending character code for each segment, last = 0xFFFF.
    uint16_t reservedPad; //This value should be zero
    uint16_t *startCode; //[segCount]; //Starting character code for each segment
    uint16_t *idDelta; //[segCount]; //Delta for all character codes in segment
    uint16_t *idRangeOffset; //[segCount]; //Offset in bytes to glyph indexArray, or 0
    uint16_t *glyphIndexArray; //[variable]; //Glyph index array
} format4_t;

//TODO: format 12

typedef struct cmap_table {
    cmap_header header;
    cmap_encoding_subtable *subtable;
    uint16_t *glyph_map;
} cmap_table;

//TODO: idk pass dir as ptr
cmap_table parse_cmap(table_metadata *cmap_metadata, FILE *ttf_file);

void free_cmap(cmap_table cmap);


#endif //TEXT_RENDERING_CMAP_H
