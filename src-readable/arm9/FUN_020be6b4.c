// FUN_020be6b4 - readable. matched: src/arm9/FUN_020be6b4.c
/* Compute the fixed-point average 2D displacement vector across non-matching collision neighbors. */
#include "psz_upper_v7.h"

void ColWorld_AverageNeighborDisp(s32 world_ctx, s32 query_id, UpperVec2 *out_disp)
{
    s32 weight_fx;
    s32 *query_group;
    UpperColNeighborNode *node;
    {
        s32 zero_x = g_ZeroVec2.x;
        s32 zero_y = g_ZeroVec2.y;
        out_disp->x = zero_x;
        out_disp->y = zero_y;
    }
    weight_fx = 0;
    query_group = ColWorld_GetQueryGroup(world_ctx, query_id);
    for (node = ColWorld_GetNeighborHead(world_ctx, query_id); node; node = node->next) {
        UpperColNeighborSub *sub_rec = &node->sub;
        if (sub_rec->owner_group != query_group[1]) {
            weight_fx += UPPER_FX_ONE;
            out_disp->x += sub_rec->disp_x;
            out_disp->y += sub_rec->disp_y;
        }
    }
    if (weight_fx > UPPER_FX_ONE) {
        s32 inv_weight = FX_Div(UPPER_FX_ONE, weight_fx);
        out_disp->x = UPPER7_FX_MUL_ROUND(out_disp->x, inv_weight);
        out_disp->y = UPPER7_FX_MUL_ROUND(out_disp->y, inv_weight);
    }
}
