// FUN_020bfdf4 - readable. matched: src/arm9/FUN_020bfdf4.c
/* Test 2D circle vs oriented bounding box overlap and optionally compute the separation vector. */
#include "psz_arm9_final_d.h"

int FdColl2D_CircleVsObb(const FdCircle2D *circle, const FdObb2D *obb, FdVec2Fx *sep_out)
{
    FdVec2Fx edge_centers[2], edge_axes[2];
    FdCircle2D corner;
    FdVec2Fx contact, delta_dir;
    int edge_extents[2];
    FdVec2Fx work_a, work_b;
    int radius, dx, dy, proj_u, proj_v, sign_u, sign_v, edge_idx, hit_edge, line_c1;
    FdVec2Fx *cur_center, *cur_axis;
    s64 line_a1, line_b1, line_a2, line_b2, line_c2;

    FdColl2D_ClosestPointOnObb(&circle->center, *obb, &contact);
    radius = circle->radius;
    {
        s64 r64 = radius;
        dy = circle->center.y - contact.y;
        dx = circle->center.x - contact.x;
        if (FD_FX_SQUARE(dx) + FD_FX_SQUARE(dy) > FD_FX_MUL64(r64, r64))
            return 0;
    }
    if (!sep_out)
        return 1;
    FdVec2_Sub(&delta_dir, &circle->center, &obb->center);
    if (FdFx_Abs(FX_Sqrt(FdVec2_LenSq(&delta_dir))) <= 4) {
        delta_dir.x = FD_FX_ONE;
        delta_dir.y = 0;
    }
    proj_u = FdVec2_Dot(&delta_dir, &obb->axis[0]);
    proj_v = FdVec2_Dot(&delta_dir, &obb->axis[1]);
    if (FdFx_Abs(proj_u) <= 4) {
        FdVec2_Normalize(&delta_dir);
        FdVec2_ScaleInPlace(&delta_dir, obb->extent[1] + radius);
        FdVec2_Add(&contact, &obb->center, &delta_dir);
    } else if (FdFx_Abs(proj_v) <= 4) {
        FdVec2_Normalize(&delta_dir);
        FdVec2_ScaleInPlace(&delta_dir, obb->extent[0] + radius);
        FdVec2_Add(&contact, &obb->center, &delta_dir);
    } else {
        if (proj_u > 0 && proj_v > 0) {
            sign_u = 1;
            sign_v = 1;
        } else if (proj_u > 0 && proj_v < 0) {
            sign_u = 1;
            sign_v = -1;
        } else if (proj_u < 0 && proj_v > 0) {
            sign_u = -1;
            sign_v = 1;
        } else {
            sign_u = -1;
            sign_v = -1;
        }
        FdVec2_Copy(&edge_axes[0], &obb->axis[0]);
        FdVec2_Scale(&work_a, &obb->axis[1], (obb->extent[1] + circle->radius) * sign_v);
        FdVec2_Add(&edge_centers[0], &obb->center, &work_a);
        edge_extents[0] = obb->extent[0];
        FdVec2_Copy(&edge_axes[1], &obb->axis[1]);
        FdVec2_Scale(&work_a, &obb->axis[0], (obb->extent[0] + circle->radius) * sign_u);
        FdVec2_Add(&edge_centers[1], &obb->center, &work_a);
        edge_extents[1] = obb->extent[1];
        FdVec2_Scale(&work_a, &obb->axis[0], sign_u * obb->extent[0]);
        FdVec2_Scale(&work_b, &obb->axis[1], sign_v * obb->extent[1]);
        FdVec2_Add(&corner.center, &work_a, &work_b);
        corner.center.x += obb->center.x;
        corner.center.y += obb->center.y;
        corner.radius = circle->radius;

        hit_edge = 0;
        line_a1 = delta_dir.y;
        line_b1 = -delta_dir.x;
        line_c1 = -(FD_FX_MUL64(line_a1, obb->center.x) + FD_FX_MUL64(line_b1, obb->center.y));
        for (edge_idx = 0; edge_idx < 2; edge_idx++) {
            cur_center = &edge_centers[edge_idx];
            cur_axis = &edge_axes[edge_idx];
            line_a2 = cur_axis->y;
            line_b2 = -cur_axis->x;
            line_c2 = -(FD_FX_MUL64(line_a2, cur_center->x) + FD_FX_MUL64(line_b2, cur_center->y));
            contact.x = FX_Div(FD_FX_MUL(line_c1, line_b2) - FD_FX_MUL64(line_c2, line_b1),
                               FD_FX_MUL64(line_b1, line_a2) - FD_FX_MUL64(line_b2, line_a1));
            contact.y = FX_Div(FD_FX_MUL64(line_a1, line_c2) - FD_FX_MUL64(line_a2, line_c1),
                               FD_FX_MUL64(line_b1, line_a2) - FD_FX_MUL64(line_b2, line_a1));
            FdVec2_Sub(&work_a, &contact, &obb->center);
            if (FdFx_Abs(FdVec2_Dot(&work_a, cur_axis)) <= edge_extents[edge_idx]) {
                hit_edge = 1;
                break;
            }
        }
        if (!hit_edge) {
            work_a.x = delta_dir.x;
            work_a.y = delta_dir.y;
            FdVec2_Normalize(&work_a);
            FdColl2D_RayVsCircle(&obb->center, &work_a, &corner, &contact);
        }
    }
    FdVec2_Sub(sep_out, &contact, &circle->center);
    return 1;
}
