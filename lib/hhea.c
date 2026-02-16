//
// Created by agmui on 2/7/26.
//

#include "hhea.h"

hhea_t parse_hhea(table_metadata *metadata, FILE *ttf_file) {
    hhea_t hhea;
    fseek(ttf_file, metadata->offset, SEEK_SET);
    fread(&hhea, sizeof hhea, 1, ttf_file);

    const int HHEA_NUM_FIELDS = 16;
    hhea.version = swap_endianness_u32(hhea.version);
    int16_t *hhea_entry = &hhea.ascent;
    for (int i = 0; i < HHEA_NUM_FIELDS; ++i) {
        *hhea_entry = swap_endianness_16(*hhea_entry);
        hhea_entry++;
    }
    return hhea;
}
