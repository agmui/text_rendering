//
// Created by agmui on 1/28/26.
//
#include "maxp.h"

maxp_table_t parse_maxp(table_metadata *metadata, FILE *ttf_file) {
    maxp_table_t maxp_table;

    fseek(ttf_file, metadata->offset, SEEK_SET);
    fread(&maxp_table, sizeof maxp_table, 1, ttf_file);
    maxp_table.version = swap_endianness_u32(maxp_table.version);
    uint16_t *maxp_entry = &maxp_table.numGlyphs;
    const int MAXP_NUM_FIELDS = 14;
    for (int i = 0; i < MAXP_NUM_FIELDS; ++i) {
        *maxp_entry = swap_endianness_u16(*maxp_entry);
        maxp_entry++;
    }
    return maxp_table;
}
