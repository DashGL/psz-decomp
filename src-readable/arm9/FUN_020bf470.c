// FUN_020bf470 - readable. matched: src/arm9/FUN_020bf470.c
/* Compute the minimal enclosing 2D bounding circle containing two input circles. */
#include <psz_engine_v5.h>

s32 Col2D_MergeBoundingCircles(Col2dCircle *out_circle, Col2dCircle *circle_a,
                               Col2dCircle *circle_b)
{
    Vec2Fx delta;
    const Vec2Fx *delta_ptr = &delta;
    fx32 center_dist;

    delta.x = circle_b->center.x - circle_a->center.x;
    delta.y = circle_b->center.y - circle_a->center.y;
    center_dist = FX_Sqrt(Eng5_FxMul(delta_ptr->x, delta_ptr->x) +
                          Eng5_FxMul(delta_ptr->y, delta_ptr->y));
    if (circle_a->radius >= circle_b->radius) {
        if (circle_a->radius >= center_dist + circle_b->radius) {
            out_circle->center = circle_a->center;
            out_circle->radius = circle_a->radius;
            return 1;
        }
    } else if (circle_b->radius >= center_dist + circle_a->radius) {
        out_circle->center = circle_b->center;
        out_circle->radius = circle_b->radius;
        return 1;
    }
    if (center_dist <= 0)
        return 0;
    {
        Col2dCircle merged;
        fx32 blend;

        merged.radius = (center_dist + circle_a->radius + circle_b->radius) / 2;
        blend = FX_Div(merged.radius - circle_a->radius, center_dist);
        merged.center.x = circle_a->center.x + Eng5_FxMul(delta.x, blend);
        merged.center.y = circle_a->center.y + Eng5_FxMul(delta.y, blend);
        out_circle->center = merged.center;
        out_circle->radius = merged.radius;
    }
    return 1;
}
