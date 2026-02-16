#include "lib/font.h"
#include "demos/glyf_utils.h"
#include "demos/font_viewer_entrypoint.h"

const int left_side_padding = 20;

int x_offset;
int y_offset;

int debug_x = 50;
int debug_y = 150;

void init(ttf_font *) {
    if (font_size == 0) font_size = 1100;
    x_offset = screenWidth / 4 + 40;
    y_offset = screenHeight * 9 / 10;
    if (start == 0) start = 'B';
}

void render_loop(ttf_font *f) {
    basic_movement(&x_offset, &y_offset, &font_size);

    draw_glyf_guides(f, raylib_font, (wchar_t) start, font_size, x_offset, y_offset);

    /*
    // font_size %= 1200;
    // font_size += font_size / 32 + 1;

    const point start = {900, 600};
    const point control = {500, 10};
    const point end = {20, 800};
    // point bezier_points[BEZIER_NUM_SEGMENTS + 1];
    glyf_t *g = get_glyf(f, 'B');
    point *bezier_points = g->points;
    // draw_bezier(start, control, end, BEZIER_NUM_SEGMENTS, bezier_points);
    for (int k = 0; k < BEZIER_NUM_SEGMENTS; ++k) {
        DrawLine(bezier_points[k].x + x_offset,
                 bezier_points[k].y + y_offset,
                 bezier_points[k + 1].x + x_offset,
                 bezier_points[k + 1].y + y_offset,
                 MAGENTA);
    }


    Vector2 mouse_pos = GetMousePosition();
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        debug_x = (mouse_pos.x);
        debug_y = (mouse_pos.y);
    }

    point r = {debug_x + x_offset, debug_y - y_offset};
    point res = bezier_intersect(start.y, control.y, end.y, r);
    if (res.x != NAN) {
        point bez_point = bezier_curve(start, control, end, res.x);
        if (0 <= res.x && res.x <= 1 && bez_point.x > r.x) {
            DrawCircle(bez_point.x + x_offset, bez_point.y + y_offset, 5, GREEN);
        }
    }
    if (res.y != NAN) {
        point bez_point = bezier_curve(start, control, end, res.y);
        if (0 <= res.y && res.y <= 1 && bez_point.x > r.x) {
            DrawCircle(bez_point.x + x_offset, bez_point.y + y_offset, 5, BLUE);
        }
    }

    DrawCircle(debug_x, debug_y, 5, WHITE);
    DrawText(TextFormat("%d, %d", debug_x, debug_y), debug_x, debug_y - 20, 10, GREEN);
    */
}

void de_init() {
}
