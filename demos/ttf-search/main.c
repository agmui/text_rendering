#include "../test_text.h"
#include "lib/font.h"
#include "demos/glyf_utils.h"
#include "demos/font_viewer_entrypoint.h"
#include <wchar.h>

int pen_y_offset;
int pen_x_offset;

const int left_side_padding = 10 + 40;
Texture2D texture;

texture_params_t texture_params = {0, 800, 30, NULL};

void init(ttf_font *f) {
    pen_x_offset = 20;
    pen_y_offset = 200;


    size_t height = 0;
    size_t width = 0;
    texture_params.glyf_id_start = start;
    texture_params.glyf_id_end = (stop != 0) ? stop : f->maxp.numGlyphs;
    if (font_size == 0) font_size = 30;
    texture_params.font_size = font_size;
    rgb *output_buff = output_texture_rgb(f, font_size, &texture_params, &width, &height);
    Image img = {
        .data = output_buff,
        .width = width,
        .height = height,
        .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8,
        .mipmaps = 1
    };
    texture = LoadTextureFromImage(img); // Upload CPU (RAM) image to GPU (VRAM)
    UnloadImage(img);
}

int x_offset = 10, y_offset = 200;

void render_loop(ttf_font *) {
    DrawTextureEx(texture, (Vector2){pen_x_offset, pen_y_offset}, 0, font_size / 30, WHITE);
    basic_movement(&pen_x_offset, &pen_y_offset, &font_size);
}

void de_init() {
    free(texture_params.offset_mapping);
    UnloadTexture(texture);
}
