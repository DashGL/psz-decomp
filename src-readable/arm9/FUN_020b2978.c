// FUN_020b2978 - readable. matched: src/arm9/FUN_020b2978.c
/* Decide whether a branch room may attach to anchor based on neighbors and budget chance. */
#include <psz_shop_ui.h>

int RoomGen_CanPlaceBranch(RoomGenCtx *ctx, const RoomNode *candidate, const RoomNode *anchor)
{
    int edge_idx;
    int budget;

    if (anchor->exit_count >= ROOM_EXIT_LIMIT)
        return 0;
    for (edge_idx = 0; edge_idx < ROOM_NEIGHBOR_COUNT; edge_idx++) {
        if (anchor->neighbor_ids[edge_idx] >= 0) {
            RoomNode *neighbor = RoomTable_Get(ctx->room_table, anchor->neighbor_ids[edge_idx]);

            if (neighbor && neighbor->exit_count)
                return 0;
        }
    }
    if (candidate->grid_x != candidate->grid_y)
        return 0;
    if (ShopUi_BoolEnum(candidate->flags & ROOM_FLAG_BRANCH))
        return AreaGen_RandBounded(ROOM_PERCENT_SCALE) < ShopUi_SignedByteToU32(ctx->params->branch_chance);
    budget = ctx->expand_list->max_branches;
    if (budget <= 0)
        return 0;
    {
        u32 placed = ctx->placed_count;
        u32 target = ctx->target_count;

        if (target < placed)
            return 0;
        return AreaGen_RandBounded(budget) < target - placed;
    }
}
