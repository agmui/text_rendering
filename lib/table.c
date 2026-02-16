//
// Created by agmui on 1/24/26.
//

#include "table_def.h"

#include <malloc.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>


uint32_t CalcTableChecksum(uint32_t *table, uint32_t numberOfBytesInTable) {
    uint32_t sum = 0;
    uint32_t nLongs = (numberOfBytesInTable + 3) / 4;
    while (nLongs-- > 0)
        sum += *table++;
    return sum;
}

// Note: ttf_file must be valid
font_directory parse_font_dir(FILE *ttf_file) {
    font_directory dir;

    offset_subtable_t *subtable = &dir.offset_subtable;
    fread(subtable, sizeof(offset_subtable_t), 1, ttf_file);


    subtable->scaler_type = swap_endianness_u32(subtable->scaler_type);
    subtable->numTables = swap_endianness_u16(subtable->numTables);
    subtable->searchRange = swap_endianness_u16(subtable->searchRange);
    subtable->entrySelector = swap_endianness_u16(subtable->entrySelector);
    subtable->rangeShift = swap_endianness_u16(subtable->rangeShift);

    dir.table_directory = malloc(sizeof(table_metadata) * subtable->numTables);
    table_metadata *table_directory = dir.table_directory;
    fread(table_directory, sizeof(table_metadata), subtable->numTables, ttf_file);

    printf("num tables: %d\n", subtable->numTables);
    for (table_metadata *table = table_directory; table != &table_directory[subtable->numTables]; table++) {
        table->checkSum = swap_endianness_u32(table->checkSum);
        table->offset = swap_endianness_u32(table->offset);
        table->length = swap_endianness_u32(table->length);

        printf("tag: %.4s, offset: %d, length: %d\n", (char *) &table->tag, table->offset, table->length);
    }


    //TODO: run checksum

    return dir;
}

bool is_valid_ttf() {
    //TODO: check if all required tables are in ttf
}

void free_font_dir(font_directory dir) {
    free(dir.table_directory);
}

uint16_t
get_glyph_index(FILE *ttf_file, size_t base, uint16_t idRangeOffset, uint16_t startCode, uint16_t idDelta, uint16_t c) {
    if (idRangeOffset != 0) {
        // From Microsoft docs:
        // This obscure indexing trick works because glyphIdArray immediately follows idRangeOffset in the font file.
        //                int glyph_id = *(f.idRangeOffset[i] / 2
        //                                 + (c - f.startCode[i])
        //                                 + &f.idRangeOffset[i]);
        int offset = idRangeOffset / 2 + (c - startCode);

        //                fseek(ttf_file, table->offset + subtable[0].offset, SEEK_SET);
        fseek(ttf_file, base + offset, SEEK_SET);
        uint16_t glyph_id;
        fread(&glyph_id, sizeof glyph_id, 1, ttf_file);
        printf("glyphId: %d\n", glyph_id);

        if (glyph_id != 0)
            return (glyph_id + idDelta) & 0xFFFF;
        else
            return 0; // missing glyph
    } else {
        return (c + idDelta) & 0xFFFF;
    }
}

table_metadata *get_table(font_directory dir, uint32_t tag) {
    tag = swap_endianness_u32(tag); //TODO: change tag arge to be const void* or ptr so u dont have to do swap
    table_metadata *table_directory = dir.table_directory;
    table_metadata *table;
    bool found_table = false;
    for (table = table_directory;
         table != &table_directory[dir.offset_subtable.numTables - 1]; table++) {
        if (memcmp(&table->tag, (const void *) &tag, 4) == 0) {
            found_table = true;
            break;
        }
    }

    if (!found_table) fprintf(stderr, "did not fine table \"%.4s\" in font_directory\n", (char *) &tag);
    assert(found_table && "did not fine table in font_directory");
    return table;
}
