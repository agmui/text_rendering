//
// Created by agmui on 1/28/26.
//
#include "head.h"

head_table_t parse_head(table_metadata *metadata, FILE *ttf_file) {
    fseek(ttf_file, metadata->offset, SEEK_SET);

    head_table_t head_table;
    fread(&head_table, sizeof head_table, 1, ttf_file);
    head_table.version = swap_endianness_u32(head_table.version);
    head_table.fontRevision = swap_endianness_u32(head_table.fontRevision);
    head_table.checkSumAdjustment = swap_endianness_u32(head_table.checkSumAdjustment);
    head_table.magicNumber = swap_endianness_u32(head_table.magicNumber);
    head_table.flags = swap_endianness_u16(head_table.flags);
    head_table.unitsPerEm = swap_endianness_u16(head_table.unitsPerEm);
    head_table.created = swap_endianness_64(head_table.created);
    head_table.modified = swap_endianness_64(head_table.modified);
    head_table.xMin = swap_endianness_16(head_table.xMin);
    head_table.yMin = swap_endianness_16(head_table.yMin);
    head_table.xMax = swap_endianness_16(head_table.xMax);
    head_table.yMax = swap_endianness_16(head_table.yMax);
    head_table.macStyle = swap_endianness_u16(head_table.macStyle);
    head_table.lowestRecPPEM = swap_endianness_u16(head_table.lowestRecPPEM);
    head_table.fontDirectionHint = swap_endianness_16(head_table.fontDirectionHint);
    head_table.indexToLocFormat = swap_endianness_16(head_table.indexToLocFormat);
    assert(head_table.indexToLocFormat == 0 || head_table.indexToLocFormat == 1);
    head_table.glyphDataFormat = swap_endianness_16(head_table.glyphDataFormat);
    return head_table;
}
