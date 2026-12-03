// FUN_020bfa28 - readable. matched: src/arm9/FUN_020bfa28.c
/* Test two 2D axis-aligned rectangles for overlap and optionally compute the minimum-time separation vector. */
#include "psz_game_v10.h"

int Rect2D_ComputeSeparation(const G10Rect2D *rect_a, const G10Rect2D *rect_b, G10ColPoint *out_sep)
{
    G10ColPoint delta;
    int a_min_x, a_min_y, a_max_x, a_max_y;
    int b_min_x, b_min_y, b_max_x, b_max_y;
    int edge_ax, edge_ay, edge_bx, edge_by, pen_x, pen_y, time_x, time_y;

    b_min_x = rect_b->min_x;
    a_max_x = rect_a->max_x;
    if (a_max_x < b_min_x || (a_min_x = rect_a->min_x) > (b_max_x = rect_b->max_x))
        return 0;
    b_min_y = rect_b->min_y;
    a_max_y = rect_a->max_y;
    if (a_max_y < b_min_y || (a_min_y = rect_a->min_y) > (b_max_y = rect_b->max_y))
        return 0;
    if (!out_sep)
        return 1;
    delta.x = (a_min_x + a_max_x) / 2 - (b_min_x + b_max_x) / 2;
    delta.y = (a_min_y + a_max_y) / 2 - (b_min_y + b_max_y) / 2;
    if (G10_IntAbs(FX_Sqrt(G10_Vec2DotSelf(&delta))) <= G10_RECT_EPSILON) {
        delta.x = G10_RECT_UNIT_FX32;
        delta.y = 0;
    }
    if (delta.x >= 0 && delta.y >= 0) {
        edge_ax = rect_a->min_x;
        edge_ay = rect_a->min_y;
        edge_bx = rect_b->max_x;
        edge_by = rect_b->max_y;
    } else if (delta.x >= 0 && delta.y < 0) {
        edge_ax = rect_a->min_x;
        edge_ay = rect_a->max_y;
        edge_bx = rect_b->max_x;
        edge_by = rect_b->min_y;
    } else if (delta.x < 0 && delta.y >= 0) {
        edge_ax = rect_a->max_x;
        edge_ay = rect_a->min_y;
        edge_bx = rect_b->min_x;
        edge_by = rect_b->max_y;
    } else {
        edge_ax = rect_a->max_x;
        edge_ay = rect_a->max_y;
        edge_bx = rect_b->min_x;
        edge_by = rect_b->min_y;
    }
    pen_x = edge_bx - edge_ax;
    pen_y = edge_by - edge_ay;
    if (G10_IntAbs(delta.x) <= G10_RECT_EPSILON) {
        out_sep->x = 0;
        out_sep->y = pen_y;
    } else if (G10_IntAbs(delta.y) <= G10_RECT_EPSILON) {
        out_sep->x = pen_x;
        out_sep->y = 0;
    } else {
        time_x = FX_Div(pen_x, delta.x);
        time_y = FX_Div(pen_y, delta.y);
        if (time_x < time_y) {
            out_sep->x = pen_x;
            out_sep->y = G10_FX_MUL_ROUND(delta.y, time_x);
        } else {
            out_sep->x = G10_FX_MUL_ROUND(delta.x, time_y);
            out_sep->y = pen_y;
        }
    }
    return 1;
}
