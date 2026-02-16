//
// Created by agmui on 1/27/26.
//

#ifndef TEXT_RENDERING_FONT_H
#define TEXT_RENDERING_FONT_H

#include "table_def.h"
#include "cmap.h"
#include "glyf.h"
#include "maxp.h"
#include "hhea.h"
#include "hmtx.h"
#include "head.h"


typedef struct ttf_font {
    FILE *ttf_file;
    font_directory font_directory;

    // -- reqired: --
    maxp_table_t maxp;
    head_table_t head;
    cmap_table cmap;
    uint32_t *loca;
    glyf_t *glyf_table;
    hhea_t hhea;
    hmtx_t *hmtx;
    //name
    //post

    // -- optional --
    // cvt
    //fpgm
    //hdmx
    //kern
    //OS/2
    //prep
} ttf_font;


ttf_font *read_ttf(FILE *file);

void free_font(ttf_font *font);

glyf_t *get_glyf(ttf_font *font, wchar_t unicode_char);

wchar_t reverse_lookup(ttf_font *font, uint16_t glyf_index);

#endif //TEXT_RENDERING_FONT_H
