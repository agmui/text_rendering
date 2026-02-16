//
// Created by agmui on 1/28/26.
//

#include "cmap.h"

void print_subtables(cmap_table *cmap, table_metadata *cmap_metadata, FILE *ttf_file) {
    printf("platformID:\n");
    for (int i = 0; i < cmap->header.numSubtables; ++i) {
        printf("  ");
        switch (cmap->subtable[i].platformID) {
            case Unicode:
                printf("unicode");
                break;
            case Macintosh:
                printf("macintosh");
                break;
            case ISO:
                printf("iso");
                break;
            case Windows:
                printf("windows");
                break;
            case Custom:
                printf("custom");
                break;
            default:
                fprintf(stderr, "unknown platform");
                assert(false);
        }

        fseek(ttf_file, cmap_metadata->offset + cmap->subtable[i].offset, SEEK_SET);
        cmap_format format;
        fread(&format, sizeof format, 1, ttf_file);
        format = swap_endianness_u16(format);
        printf(", format: %d\n", format);
    }
}

void gen_map(format4_t f, FILE *ttf_file, const size_t base, uint16_t glyph_map[]) {
    for (int i = 0; i < (f.segCountX2 >> 1); ++i) {
        printf("[ %4d( %lc ) - %4d( %lc ) ] => ", f.startCode[i], f.startCode[i], f.endCode[i], f.endCode[i]);
        uint16_t glyph_index;
        for (uint16_t c = f.startCode[i]; c <= f.endCode[i]; ++c) {
            if (f.idRangeOffset[i] != 0) {
                // From Microsoft docs:
                // This obscure indexing trick works because glyphIdArray immediately follows idRangeOffset in the font file.
                uint16_t glyph_id = *(f.idRangeOffset[i] / 2 // the div 2 converts from uint16 to bytes
                                      + (c - f.startCode[i])
                                      + &f.idRangeOffset[i]);
                //                size_t offset = f.idRangeOffset[i] / 2 + (c - f.startCode[i]);
                //                fseek(ttf_file, base + offset, SEEK_SET);
                //                uint16_t glyph_id;
                //                fread(&glyph_id, sizeof glyph_id, 1, ttf_file);
                //                glyph_id = swap_endianness_u16(glyph_id);

                if (glyph_id != 0)
                    glyph_index = (glyph_id + f.idDelta[i]) & 0xFFFF;
                else
                    glyph_index = 0; // missing glyph
            } else {
                glyph_index = (c + f.idDelta[i]) & 0xFFFF;
            }

            if (c < 72) printf("%4d( %lc ) -> %4d\n", c, c, glyph_index);
            glyph_map[c] = glyph_index;
            if (c >= UINT16_MAX) break; // TODO: idk make more clean by merging into for loop
        }
        printf("[ %5d - %5d ]\n", glyph_index - (f.endCode[i] - f.startCode[i]), glyph_index);
    }
}

cmap_table parse_cmap(table_metadata *cmap_metadata, FILE *ttf_file) {
    //TODO: use table_length

    cmap_table cmap;

    fseek(ttf_file, cmap_metadata->offset, SEEK_SET);
    fread(&cmap.header, sizeof cmap.header, 1, ttf_file);
    cmap.header.version = swap_endianness_u16(cmap.header.version);
    assert(cmap.header.version == 0 && "cmap version should be 0 but is %d\n"); //TODO: return as error
    cmap.header.numSubtables = swap_endianness_u16(cmap.header.numSubtables);

    cmap.subtable = malloc(cmap.header.numSubtables * sizeof *cmap.subtable);
    fread(cmap.subtable, sizeof *cmap.subtable, cmap.header.numSubtables, ttf_file);
    for (int i = 0; i < cmap.header.numSubtables; ++i) {
        cmap.subtable[i].platformID = swap_endianness_u16(cmap.subtable[i].platformID);
        cmap.subtable[i].encodingID.unicode = swap_endianness_u16(cmap.subtable[i].encodingID.unicode);
        cmap.subtable[i].offset = swap_endianness_u32(cmap.subtable[i].offset);
    }


    printf("--cmap--\n");
    printf("num subtables: %d\n", cmap.header.numSubtables);
    print_subtables(&cmap, cmap_metadata, ttf_file);

    // logic to determin which subtable to use
    int subtable_index;
    for (subtable_index = 0; subtable_index < cmap.header.numSubtables; ++subtable_index) {
        fseek(ttf_file, cmap_metadata->offset + cmap.subtable[subtable_index].offset, SEEK_SET);
        cmap_format format;
        fread(&format, sizeof format, 1, ttf_file);
        format = swap_endianness_u16(format);
        if (format == FORMAT_4)
            break;
    }
    if (subtable_index == cmap.header.numSubtables) {
        fprintf(stderr, "ttf file only has unsupported formats (currently only format 4 is supported)\n");
        free(cmap.subtable);
        exit(1);
        //TODO: properly pass error by value
    }

    fseek(ttf_file, cmap_metadata->offset + cmap.subtable[subtable_index].offset, SEEK_SET);
    cmap_format format;
    fread(&format, sizeof format, 1, ttf_file);
    format = swap_endianness_u16(format);
    printf("format: %d\n", format);
    switch (format) {
        case FORMAT_4: {
            format4_t f;
            f.format = FORMAT_4;
            fread(&(f.length), sizeof(uint16_t), 6, ttf_file);
            f.length = swap_endianness_u16(f.length);
            f.language = swap_endianness_u16(f.language);
            f.segCountX2 = swap_endianness_u16(f.segCountX2);
            //            f.searchRange = swap_endianness_u16(f.searchRange);
            //            f.entrySelector = swap_endianness_u16(f.entrySelector);
            //            f.rangeShift = swap_endianness_u16(f.rangeShift);
            const uint16_t seg_count = f.segCountX2 >> 1;
            f.entrySelector = ilog2(seg_count);
            f.searchRange = 1 << (f.entrySelector + 1);
            f.rangeShift = f.segCountX2 - f.searchRange;

            printf("length %d\n", f.length);
            printf("language %d\n", f.language);
            printf("segCountX2 %d\n", f.segCountX2);
            printf("searchRange %d\n", f.searchRange);
            printf("entrySelector %d\n", f.entrySelector);
            printf("rangeShift %d\n", f.rangeShift);

            int glyfIndexArray_size = 0;
            const int NUM_PARALLEL_ARR = 4;
            const size_t PARALLEL_ARR_SIZE = f.segCountX2;
            const size_t PARALLEL_ARR_TOTAL_SIZE =
                    PARALLEL_ARR_SIZE * NUM_PARALLEL_ARR + 1; // +1 is for reservedPad
            const size_t buff_length = f.length - sizeof(uint16_t) * 7; //seg_count * NUM_PARALLEL_ARR + 1;
            uint16_t buff[buff_length];
            //            fread(buff, PARALLEL_ARR_TOTAL_SIZE + glyfIndexArray_size, 1, ttf_file);
            fread(buff, buff_length, 1, ttf_file);
            for (size_t i = 0; i < buff_length; ++i)
                buff[i] = swap_endianness_u16(buff[i]);
            f.endCode = buff;
            f.reservedPad = buff[seg_count];
            f.startCode = &(buff[seg_count + 1]);
            f.idDelta = &(buff[seg_count * 2 + 1]);
            f.idRangeOffset = &(buff[seg_count * 3 + 1]);
            f.glyphIndexArray = &(buff[seg_count * 4 + 1]);

            const size_t base = cmap_metadata->offset + cmap.subtable[subtable_index].offset +
                                sizeof(uint16_t) * 6 +
                                PARALLEL_ARR_TOTAL_SIZE;

            // Note: the +1 is for entry 65535(0xffff) being set to null char
            cmap.glyph_map = calloc(0xFFFF + 1, sizeof *cmap.glyph_map); // TODO: idk properly get correct size
            if (cmap.glyph_map == NULL) {
                //TODO: properly pass error by value
                fprintf(stderr, "%s\n", "calloc return null");
                free_cmap(cmap);
                exit(1);
            }
            gen_map(f, ttf_file, base, cmap.glyph_map);


            break;
        }
        case FORMAT_12:
            assert(false && "NYI");
            break;
        case FORMAT_0:
        case FORMAT_2:
        case FORMAT_6:
        case FORMAT_8:
        case FORMAT_10:
        case FORMAT_13:
        case FORMAT_14:
            //TODO:
            assert(false && "NYI");
        default:
            fprintf(stderr, "unknown format: %d\n", format);
            exit(1);
    }

    return cmap;
}

void free_cmap(cmap_table cmap) {
    free(cmap.subtable);
    free(cmap.glyph_map);
}
