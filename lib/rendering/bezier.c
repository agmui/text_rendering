//
// Created by agmui on 1/31/26.
//

#include "bezier.h"

float lerp_f(float start, float end, float t) {
    return start + (end - start) * t;
}

point lerp_point(point start, point end, float t) {
    return (point){
        lerp_f(start.x, end.x, t),
        lerp_f(start.y, end.y, t)
    };
}

point bezier_curve(point start, point control, point end, float t) {
    point a = lerp_point(start, control, t);
    point b = lerp_point(control, end, t);
    return lerp_point(a, b, t);
}

void draw_bezier(point start, point control, point end, int num_segments, point output[num_segments + 1]) {
    for (int i = 0; i < num_segments; ++i) {
        output[i] = bezier_curve(start, control, end, (float) i / (float) num_segments);
    }
    output[num_segments] = end;
}
