// FUN_020bf584 - readable. matched: src/arm9/FUN_020bf584.c
/* Intersect a 2D ray with a circle and write the far intersection point when hit. */
#include <psz_engine_v5.h>

void Col2D_RayCircleIntersect(const Vec2Fx *ray_origin, const Vec2Fx *ray_dir,
                              const Col2dCircle *circle, Vec2Fx *out_hit)
{
    Vec2Fx rel_origin;
    Vec2Fx step_vec;
    fx32 proj;
    fx32 radius;
    fx32 dist_sq_minus_r2;
    fx32 disc;

    Vec2_Sub(&rel_origin, ray_origin, &circle->center);
    proj = Vec2_Dot(&rel_origin, ray_dir);
    radius = circle->radius;
    dist_sq_minus_r2 = Vec2_Dot(&rel_origin, &rel_origin) - ENG5_FX_MUL(radius, radius);
    disc = ENG5_FX_MUL(proj, proj) - dist_sq_minus_r2;
    if (disc >= 0) {
        fx32 ray_t = -proj + FX_Sqrt(disc);

        step_vec = *ray_dir;
        Vec2_ScaleFx(&step_vec, ray_t);
        Vec2_Add(out_hit, ray_origin, &step_vec);
    }
}
