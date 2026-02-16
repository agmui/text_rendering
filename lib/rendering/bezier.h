//
// Created by agmui on 1/31/26.
//

#ifndef TEXT_RENDERING_BEZIER_H
#define TEXT_RENDERING_BEZIER_H


typedef struct point {
    float x;
    float y;
} point;

float lerp_f(float start, float end, float t);

point lerp_point(point start, point end, float t);

point bezier_curve(point start, point control, point end, float t);

void draw_bezier(point start, point control, point end, int num_segments, point output[num_segments + 1]);

#endif //TEXT_RENDERING_BEZIER_H
