//
// Created by agmui on 1/31/26.
//

#include "loca.h"
#include <malloc.h>

//TODO: move to another file
uint32_t *parse_loca(table_metadata *local_metadata, FILE *ttf_file, head_table_t *head_table, uint16_t num_glyphs) {
    fseek(ttf_file, local_metadata->offset, SEEK_SET);
    num_glyphs++; //we need to account for the ending entry stated in the docs
    uint32_t *loca = malloc(num_glyphs * sizeof(uint32_t));
    if (head_table->indexToLocFormat == 0) {
        uint16_t offsets[num_glyphs];
        fread(offsets, sizeof offsets, 1, ttf_file);
        for (int i = 0; i < num_glyphs; ++i) //TODO: find better solution
            loca[i] = 2 * swap_endianness_u16(offsets[i]); // From docs: The local offset divided by 2 is stored.
    } else {
        fread(loca, sizeof(*loca), num_glyphs, ttf_file);
        for (int i = 0; i < num_glyphs; ++i)
            loca[i] = swap_endianness_u32(loca[i]);
    }
    return loca;
}

void free_loca(uint32_t *loca) {
    free(loca);
}
