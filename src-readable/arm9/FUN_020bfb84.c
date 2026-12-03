// FUN_020bfb84 - readable. matched: src/arm9/FUN_020bfb84.c
//
// Tests overlap between a 2D fixed-point circle and an axis-aligned rectangle.
// When overlapping and an output vector is supplied, computes the minimum
// separation push vector along the quadrant direction toward the rounded AABB
// boundary or corner arc.

#include "psz_game_v10.h"

int CircleRect2D_ComputeSeparation(G10Circle2D *circle, G10Rect2D *rect, G10ColPoint *out_push)
{
    G10Circle2D rounded;
    G10ColPoint closest, direction, corner, point, normal;
    int radius, dx, dy, bound_x, bound_y, hit_x, hit_y;

    G10_CircleClosestPtOnRect(circle, *rect, &closest);
    radius = circle->radius;
    {
        long long r64 = radius;

        dy = circle->y - closest.y;
        dx = circle->x - closest.x;
        if (G10_FX_MUL_ROUND(dx, dx) + G10_FX_MUL_ROUND(dy, dy) > G10_FX_MUL_ROUND(r64, r64))
            return 0;
    }
    if (!out_push)
        return 1;
    {
        int center_y = (rect->min_y + rect->max_y) / 2;
        int center_x = (rect->min_x + rect->max_x) / 2;

        direction.x = G10_VOL_CIRCLE_X(circle) - center_x;
        direction.y = circle->y - center_y;
    }
    if (G10_IntAbs(FX_Sqrt(G10_Vec2DotSelf(&direction))) <= 4) {
        direction.x = 4096;
        direction.y = 0;
    }
    if (direction.x >= 0 && direction.y >= 0) {
        bound_x = rect->max_x + radius;
        bound_y = rect->max_y + radius;
        G10_Vec2Copy(&corner, &rect->max_x);
    } else if (direction.x >= 0 && direction.y < 0) {
        bound_x = rect->max_x + radius;
        bound_y = rect->min_y - radius;
        corner.x = rect->max_x;
        corner.y = rect->min_y;
    } else if (direction.x < 0 && direction.y >= 0) {
        bound_x = rect->min_x - radius;
        bound_y = rect->max_y + radius;
        corner.x = rect->min_x;
        corner.y = rect->max_y;
    } else {
        bound_x = rect->min_x - radius;
        bound_y = rect->min_y - radius;
        corner.x = rect->min_x;
        corner.y = rect->min_y;
    }
    if (G10_IntAbs(direction.x) <= 4) {
        point.x = circle->x;
        point.y = bound_y;
    } else if (G10_IntAbs(direction.y) <= 4) {
        point.x = bound_x;
        point.y = circle->y;
    } else {
        hit_y = circle->y + FX_Div(G10_FX_MUL_ROUND(direction.y, bound_x - circle->x), direction.x);
        hit_x = circle->x + FX_Div(G10_FX_MUL_ROUND(direction.x, bound_y - circle->y), direction.y);
        if (rect->min_x <= hit_x && hit_x <= rect->max_x) {
            point.x = hit_x;
            point.y = bound_y;
        } else if (rect->min_y <= hit_y && hit_y <= rect->max_y) {
            point.x = bound_x;
            point.y = hit_y;
        } else {
            normal = direction;
            G10_Vec2Normalize(&normal);
            rounded.x = corner.x;
            rounded.y = corner.y;
            rounded.radius = circle->radius;
            G10_CircleRayIntersect(circle, &normal, &rounded, &point);
        }
    }
    out_push->x = point.x - circle->x;
    out_push->y = point.y - circle->y;
    return 1;
}
