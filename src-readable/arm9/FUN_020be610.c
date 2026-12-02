// FUN_020be610 - readable. matched: src/arm9/FUN_020be610.c
/* Check whether a collision handle has any significant hit displacement and optionally average hits. */
#include <psz_engine_v5.h>

s32 Col2D_HasSignificantHit(s32 col_mgr, s32 handle, void *out_avg)
{
    Col2dHitOwner *owner = Col2D_FindOwner(col_mgr, handle);

    if (owner) {
        Col2dHitNode *cursor = Col2D_GetHitList(col_mgr, handle);

        for (; cursor; cursor = cursor->next) {
            Col2dHitInfo *hit_info = &cursor->info;

            if (hit_info || hit_info->target_handle != owner->self_handle) {
                Vec2Fx *disp = ENG5_HIT_DISP_PTR(cursor);
                s32 dy = disp->y;
                s32 dx = cursor->info.disp.x;

                if (FX_Sqrt(ENG5_FX_MUL(dx, dx) + ENG5_FX_MUL(dy, dy)) > COL2D_HIT_DIST_THRESHOLD) {
                    if (out_avg)
                        Col2D_ComputeAverageHit(col_mgr, handle, out_avg);
                    return 1;
                }
            }
        }
    }
    return 0;
}
