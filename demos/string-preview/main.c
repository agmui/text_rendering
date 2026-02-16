#include "../test_text.h"
#include "lib/font.h"
#include "demos/glyf_utils.h"
#include "demos/font_viewer_entrypoint.h"
#include <wchar.h>


const int left_side_padding = 20;

int x_offset = 10;
int y_offset = 250;

bool reload = true;
Texture2D texture;

texture_params_t texture_params = {0, 1, 30, NULL};

void init(ttf_font *f) {
    if (font_size == 0) font_size = 30;
    texture_params.glyf_id_start = start;
    texture_params.glyf_id_end = (stop != 0) ? stop : f->maxp.numGlyphs;
    texture_params.font_size = font_size;
}

void render_loop(ttf_font *f) {
    basic_movement(&x_offset, &y_offset, &font_size);

    if (reload) {
        reload = false;
        size_t height = 0;
        size_t width = 0;
        texture_params.font_size = font_size;
        if (texture_params.offset_mapping != NULL) free(texture_params.offset_mapping);
        uint8_t *output_buff = output_texture_gray(f, font_size, &texture_params, &width, &height);
        const Image img = {
            .data = output_buff,
            .width = width,
            .height = height,
            .format = PIXELFORMAT_UNCOMPRESSED_GRAYSCALE,
            .mipmaps = 1
        };
        texture = LoadTextureFromImage(img); // Upload CPU (RAM) image to GPU (VRAM)
        UnloadImage(img);
    }
    DrawText("press R to reload font", 10, 180, 20, GRAY);
    if (IsKeyPressed(KEY_R)) {
        printf("reload\n");
        reload = true;
    }

    int pen_x_offset = x_offset;
    int pen_y_offset = y_offset; //100;//screenHeight / 2;

    draw_codepoint_texture(texture, texture_params, f, '6', pen_x_offset, pen_y_offset);
    pen_x_offset += 20;
    draw_codepoint_texture(texture, texture_params, f, '7', pen_x_offset, pen_y_offset);
    pen_x_offset -= 20;
    pen_y_offset += 50;
    draw_codepoints_texture(texture, texture_params, f, lorem_ipsum, (sizeof lorem_ipsum) / sizeof(wchar_t),
                            pen_x_offset, pen_y_offset);

    pen_y_offset += 6 * font_size;
    draw_codepoints_texture(texture, texture_params, f, quick_brown_fox, (sizeof quick_brown_fox) / sizeof(wchar_t),
                            pen_x_offset,
                            pen_y_offset);
    pen_y_offset += 1.5 * font_size;
    draw_codepoints_texture(texture, texture_params, f, mr_jock, (sizeof mr_jock) / sizeof(wchar_t), pen_x_offset,
                            pen_y_offset);
    pen_y_offset += 1.5 * font_size;
    draw_codepoints_texture(texture, texture_params, f, packed_my_box, (sizeof packed_my_box) / sizeof(wchar_t),
                            pen_x_offset,
                            pen_y_offset);
    pen_y_offset += 1.5 * font_size;
    draw_codepoints_texture(texture, texture_params, f, five_boxing_wiz, (sizeof five_boxing_wiz) / sizeof(wchar_t),
                            pen_x_offset,
                            pen_y_offset);

    //TODO: implement graphemes and layout engine
    // pen_y_offset += 2 * font_size;
    // const wchar_t arabic_help_text[] = L"Arabic:";
    // draw_codepoints_texture(texture, texture_params, f, arabic_help_text, (sizeof arabic_help_text) / sizeof(wchar_t), pen_x_offset, pen_y_offset);
    // pen_y_offset += 1.5 * font_size;
    // draw_codepoints_texture(texture, texture_params, f, Al_Farahidi_poem, (sizeof Al_Farahidi_poem) / sizeof(wchar_t), pen_x_offset, pen_y_offset);
    // pen_y_offset += 2 * font_size;

    pen_y_offset += 3 * font_size;
    const wchar_t bulgarian_help_text[] = L"Bulgarian:";
    draw_codepoints_texture(texture, texture_params, f, bulgarian_help_text,
                            (sizeof bulgarian_help_text) / sizeof(wchar_t), pen_x_offset, pen_y_offset);
    pen_y_offset += 1.5 * font_size;
    draw_codepoints_texture(texture, texture_params, f, bulgarian, (sizeof bulgarian) / sizeof(wchar_t), pen_x_offset,
                            pen_y_offset);
    pen_y_offset += 2 * font_size;

    const wchar_t chinese_help_text[] = L"Chinese:";
    draw_codepoints_texture(texture, texture_params, f, chinese_help_text, (sizeof chinese_help_text) / sizeof(wchar_t),
                            pen_x_offset, pen_y_offset);
    pen_y_offset += 1.5 * font_size;
    draw_codepoints_texture(texture, texture_params, f, Li_Bai_poem, (sizeof Li_Bai_poem) / sizeof(wchar_t),
                            pen_x_offset, pen_y_offset);

    pen_y_offset += 10 * font_size;
    const wchar_t emotocons_help_text[] = L"Emotocons:";
    draw_codepoints_texture(texture, texture_params, f, emotocons_help_text,
                            (sizeof emotocons_help_text) / sizeof(wchar_t), pen_x_offset, pen_y_offset);
    pen_y_offset += 2 * font_size;
    draw_codepoints_texture(texture, texture_params, f, stare, (sizeof stare) / sizeof(wchar_t), pen_x_offset,
                            pen_y_offset);
    pen_y_offset += 3 * font_size;
    draw_codepoints_texture(texture, texture_params, f, bear, (sizeof bear) / sizeof(wchar_t), pen_x_offset,
                            pen_y_offset);
    pen_y_offset += 3 * font_size;
    draw_codepoints_texture(texture, texture_params, f, table_flip, (sizeof table_flip) / sizeof(wchar_t), pen_x_offset,
                            pen_y_offset);
    pen_y_offset += 5 * font_size;


    draw_codepoints_texture(texture, texture_params, f, cowsay, (sizeof cowsay) / sizeof(wchar_t), pen_x_offset,
                            pen_y_offset);
    pen_x_offset += 20 * font_size;
    draw_codepoints_texture(texture, texture_params, f, roflcopter, (sizeof roflcopter) / sizeof(wchar_t), pen_x_offset,
                            pen_y_offset);
    pen_x_offset += 15 * font_size;
    draw_codepoints_texture(texture, texture_params, f, spoopy, (sizeof spoopy) / sizeof(wchar_t), pen_x_offset,
                            pen_y_offset);
}

void de_init() {
    free(texture_params.offset_mapping);
    UnloadTexture(texture); // Texture unloading
}
