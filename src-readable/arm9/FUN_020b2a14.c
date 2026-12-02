// FUN_020b2a14 - readable. matched: src/arm9/FUN_020b2a14.c
/* Walk an unlocked room chain along exit_dir, offsetting each room's grid coordinates by (dx, dy). */
#include <psz_shop_ui.h>

void RoomGen_ShiftChainCoords(RoomGenCtx *ctx, RoomNode *node, int dx, int dy)
{
    while (ShopUi_IsFlagClear(node->flags, ROOM_FLAG_LOCKED)) {
        int next_idx;

        node->grid_x += dx;
        node->grid_y += dy;
        next_idx = RoomGridCell_GetExit(node, node->exit_dir);
        node = RoomTable_Get(ctx->room_table, next_idx);
        if (node == 0)
            break;
    }
}
