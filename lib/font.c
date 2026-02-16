//
// Created by agmui on 1/27/26.
//

#include "font.h"
#include "glyf.h"
#include "table_def.h"
#include "loca.h"

#include <malloc.h>

ttf_font *read_ttf(FILE *ttf_file) {
    ttf_font *font = malloc(sizeof(ttf_font));
    font->ttf_file = ttf_file;
    font->font_directory = parse_font_dir(ttf_file);

    table_metadata *maxp_metadata = get_table(font->font_directory, 'maxp');
    font->maxp = parse_maxp(maxp_metadata, ttf_file);

    table_metadata *head_metadata = get_table(font->font_directory, 'head');
    font->head = parse_head(head_metadata, ttf_file);

    table_metadata *hhea_metadata = get_table(font->font_directory, 'hhea');
    font->hhea = parse_hhea(hhea_metadata, ttf_file);

    table_metadata *hmtx_metadata = get_table(font->font_directory, 'hmtx');
    //TODO: maybe can free this early, cuz all we need is lsb and rsb?
    font->hmtx = parse_hmtx(hmtx_metadata, ttf_file, font->hhea.numOfLongHorMetrics, font->maxp.numGlyphs);

    table_metadata *cmap_metadata = get_table(font->font_directory, 'cmap');
    font->cmap = parse_cmap(cmap_metadata, ttf_file);

    table_metadata *loca_metadata = get_table(font->font_directory, 'loca'); // TODO: refactor other files
    font->loca = parse_loca(loca_metadata, ttf_file, &font->head, font->maxp.numGlyphs);

    table_metadata *glyf_metadata = get_table(font->font_directory, 'glyf'); // TODO: refactor other files
    font->glyf_table = parse_glyf(glyf_metadata, ttf_file, font->loca, font->maxp.numGlyphs, font->hmtx,
                                  font->hhea.numOfLongHorMetrics);

    return font;
}

void free_font(ttf_font *font) {
    free_glyf(font->glyf_table, font->maxp.numGlyphs);
    free_loca(font->loca);
    free_cmap(font->cmap);
    free_hmtx(font->hmtx);
    free_font_dir(font->font_directory);
    free(font);
}

glyf_t *get_glyf(ttf_font *font, wchar_t unicode_char) {
    //TODO: check bounds
    uint16_t glyf_index = font->cmap.glyph_map[unicode_char];
    return &(font->glyf_table[glyf_index]);
}

wchar_t reverse_lookup(ttf_font *font, uint16_t glyf_index) {
    for (wchar_t unicode_char = 0; unicode_char < NUM_GLYPHS_SUPPORTED; ++unicode_char)
        if (font->cmap.glyph_map[unicode_char] == glyf_index)
            return unicode_char;
    printf("err: glyf not found");
    return 0;
}
