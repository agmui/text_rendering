//
// Created by agmui on 1/24/26.
//

#ifndef TEXT_RENDERING_TABLE_DEF_H
#define TEXT_RENDERING_TABLE_DEF_H

#include <byteswap.h> //TODO: look into?
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef int16_t shortFrac; // 16-bit singed fraction
typedef uint32_t Fixed; //16.16-bit signed fixed-point number
typedef int16_t FWord;
// 16-bit signed integer that describes a quantity in FUnits, the smallest measurable distance in em space.
typedef uint16_t uFWord;
//16-bit unsigned integer that describes a quantity in FUnits, the smallest measurable distance in em space.
typedef int16_t F2Dot14; // Format 2.14: 16-bit signed fixed number with the low 14 bits representing fraction.
typedef int64_t longDateTime;
//The long internal format of a date in seconds since 12:00 midnight, January 1, 1904. It is represented as a signed 64-bit integer.


// Source - https://stackoverflow.com/questions/19275955/convert-little-endian-to-big-endian
// Posted by chux, modified by community. See post 'Timeline' for change history
// Retrieved 2026-01-24, License - CC BY-SA 4.0

// Swap endian (big to little) or (little to big)
static inline int64_t swap_endianness_64(int64_t n) {
    //TODO: test else case
#if defined(__GNUC__) || defined(__clang__)
    return __builtin_bswap64(n);
#elif defined(_MSC_VER)
    return _byteswap_ulong(n);
#else
    int64_t res;
    int64_t b0, b1, b2, b3, b4, b5, b6, b7;

    b0 = (n & 0x00000000000000ff) << 40u;
    b1 = (n & 0x000000000000ff00) << 32u;
    b2 = (n & 0x0000000000ff0000) << 24u;
    b3 = (n & 0x00000000ff000000) << 8u;
    b4 = (n & 0x000000ff00000000) >> 8u;
    b5 = (n & 0x0000ff0000000000) >> 24u;
    b6 = (n & 0x00ff000000000000) >> 32u;
    b7 = (n & 0xff00000000000000) >> 40u;

    res = b0 | b1 | b2 | b3 | b4 | b5 | b6 | b7;
    return res;
#endif
}

static inline uint32_t swap_endianness_u32(uint32_t n) {
#if defined(__GNUC__) || defined(__clang__)
    return __builtin_bswap32(n);
#elif defined(_MSC_VER)
    return _byteswap_ulong(n);
#else
    uint32_t res;
    uint32_t b0, b1, b2, b3;

    b0 = (n & 0x000000ff) << 24u;
    b1 = (n & 0x0000ff00) << 8u;
    b2 = (n & 0x00ff0000) >> 8u;
    b3 = (n & 0xff000000) >> 24u;

    res = b0 | b1 | b2 | b3;
    return res;
#endif
}

static inline uint16_t swap_endianness_u16(uint16_t n) {
#if defined(__GNUC__) || defined(__clang__)
    return __builtin_bswap16(n);
#elif defined(_MSC_VER)
    return _byteswap_ushort(n);
#else
    return (n << 8u) | (n >> 8u);
#endif
}

static inline int16_t swap_endianness_16(int16_t n) {
#if defined(__GNUC__) || defined(__clang__)
    return __builtin_bswap16(n);
#elif defined(_MSC_VER)
    return _byteswap_ushort(n);
#else
    return (n << 8u) | (n >> 8u);
#endif
}


// Source - https://stackoverflow.com/questions/47074126/log2-of-an-integer-that-is-a-power-of-2
// Posted by Paul R, modified by community. See post 'Timeline' for change history
// Retrieved 2026-01-26, License - CC BY-SA 3.0

#if defined(__GNUC__) || defined(__clang__)
#define clz(n) __builtin_clz(n)
#elif defined(_MSC_VER)
#define clz(n) __lzcnt32(n)
#else

// Source - https://stackoverflow.com/questions/23856596/how-to-count-leading-zeros-in-a-32-bit-unsigned-integer
// Posted by R.. GitHub STOP HELPING ICE
// Retrieved 2026-01-26, License - CC BY-SA 3.0
static inline int32_t clz(uint32_t x) {
    static const char debruijn32[32] = {
        0, 31, 9, 30, 3, 8, 13, 29, 2, 5, 7, 21, 12, 24, 28, 19,
        1, 10, 4, 14, 6, 22, 25, 20, 11, 15, 23, 26, 16, 27, 17, 18
    };
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    x++;
    return debruijn32[x * 0x076be629 >> 27];
}
#endif

static inline int32_t ilog2(uint32_t n) {
    return (8 * sizeof n) - clz(n) - 1;
}

typedef struct {
    uint32_t scaler_type; // A tag to indicate the OFA scaler to be used to rasterize this font
    uint16_t numTables; // number of tables
    uint16_t searchRange; // (maximum power of 2 <= numTables)*16
    uint16_t entrySelector; // log2(maximum power of 2 <= numTables)
    uint16_t rangeShift; // numTables*16-searchRange
} offset_subtable_t; // first thing in the font file

typedef struct {
    uint32_t tag; // 4-byte identifier
    uint32_t checkSum; // checksum for this table
    uint32_t offset; // offset from beginning of sfnt
    uint32_t length; // length of this table in byte (actual length not padded length)
} table_metadata; //TODO: find better name

typedef struct font_directory {
    offset_subtable_t offset_subtable;
    // records the number of tables in the font and provides offset information enabling quick access to the directory tables
    table_metadata *table_directory; // consists of a sequence of entries, one for each table in the font.
} font_directory;

#define NUM_GLYPHS_SUPPORTED 10886 //1743 //1024 //512

uint32_t CalcTableChecksum(uint32_t *table, uint32_t numberOfBytesInTable);

font_directory parse_font_dir(FILE *ttf_file);

bool is_valid_ttf();

void free_font_dir(font_directory dir);

table_metadata *get_table(font_directory dir, uint32_t tag);

#ifndef max
#define max(a,b) ((a) > (b) ? (a) : (b))
#endif

#ifndef min
#define min(a,b) ((a) < (b) ? (a) : (b))
#endif

#ifndef clamp
#define clamp(x, upper, lower) (min(upper, max(x, lower)))
#endif

#endif //TEXT_RENDERING_TABLE_DEF_H
