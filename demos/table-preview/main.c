#include "lib/font.h"
#include "demos/glyf_utils.h"
#include "demos/font_viewer_entrypoint.h"
#include <wchar.h>


const int left_side_padding = 60;
const int char_spacing = 80;
int x_offset = left_side_padding;
int y_offset = 300;

Font raylib_font;

void init(ttf_font *f) {
    if (font_size == 0) font_size = 120;
    if (stop == 0) stop = 0xffff;
    raylib_font = LoadFontEx(ttf_file_path, font_size, NULL, 0xffff); //TODO: load private codeplane too
}

void render_loop(ttf_font *f) {
    basic_movement(&x_offset, &y_offset, &font_size);

    int pen_x_offset = x_offset;
    int pen_y_offset = y_offset; //100;//screenHeight / 2;

    const float scale = font_size / f->head.unitsPerEm;
    int newline_y_offset = pen_y_offset;
    // goes though list of all glyf ID draws all available fonts in font file
    for (wchar_t codepoint = start; codepoint < stop; ++codepoint) {
        glyf_t *glyf;
        if (codepoint > 0xffff) {
            glyf = &f->glyf_table[codepoint - (0xffff - 3564)]; // for fonts that have extra glyfs in private use plane
        } else {
            glyf = get_glyf(f, codepoint);
        }
        //TODO: do error checking to see if glyf is contained
        if (glyf->glyf_table.xMax * scale + pen_x_offset >= screenWidth) {
            pen_x_offset = left_side_padding;
            newline_y_offset += 1.45 * font_size;
        }
        if (0 <= newline_y_offset && newline_y_offset <= screenHeight + 100) {
            // screen space culling
            draw_glyf_contours(glyf, scale, pen_x_offset, newline_y_offset);
            DrawCircle(pen_x_offset, newline_y_offset, 4, DARKGREEN);

            DrawTextCodepoint(raylib_font, codepoint,
                              (Vector2){
                                  pen_x_offset - 95 * 5 * scale,
                                  newline_y_offset + 15 - font_size
                              },
                              font_size/2, GRAY
            );

            char str[7] = {0};
            sprintf(str, "U+%04X", codepoint, codepoint);
            DrawTextEx(raylib_font, str,
                       (Vector2){pen_x_offset - 15, newline_y_offset + 60 * 6 * scale - raylib_font.baseSize * scale},
                       font_size / 4, 1, ORANGE);
            //TODO: also draw codepoint num
            sprintf(str, "%d", codepoint);
            DrawTextEx(raylib_font, str,
                       (Vector2){pen_x_offset - 45, newline_y_offset + 20 * 6 * scale - raylib_font.baseSize * scale},
                       font_size / 4, 1, SKYBLUE);
        }

        pen_x_offset += glyf->glyf_table.xMax * scale + char_spacing;
    }
}

void de_init() {
}
