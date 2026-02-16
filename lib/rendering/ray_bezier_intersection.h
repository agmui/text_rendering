//
// Created by agmui on 2/10/26.
//

#ifndef TEXT_RENDERING_RAY_BEZIER_INTERSECTION_H
#define TEXT_RENDERING_RAY_BEZIER_INTERSECTION_H

#include "bezier.h"
#include "lib/glyf.h"
#include "lib/font.h"

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} rgb;

typedef struct {
    int x;
    int y;
    int width;
    int height;
} rect;

typedef struct {
    uint16_t glyf_id_start; //TODO: these should be code points
    uint16_t glyf_id_end;
    float font_size;
    rect *offset_mapping; // mapping of glyf id to offset in texture
} texture_params_t;

// int bezier_intersect(float p0, float p1, float p2, point ray);
point bezier_intersect(float p0, float p1, float p2, point ray);

// float pixel_in_glyf(const glyf_t *glyf, float x, float y, float pixel_size);
bool pixel_in_glyf(const glyf_t *glyf, float x, float y, float *closest_intersection);

rgb *output_texture_rgb(const ttf_font *f, float font_size,
                        texture_params_t *texture_params, size_t *buff_width, size_t *buff_height);


uint8_t *output_texture_gray(const ttf_font *f, float font_size,
                             texture_params_t *texture_params, size_t *buff_width, size_t *buff_height);


#endif //TEXT_RENDERING_RAY_BEZIER_INTERSECTION_H
