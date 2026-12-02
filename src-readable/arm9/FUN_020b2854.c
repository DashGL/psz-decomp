// FUN_020b2854 - readable. matched: src/arm9/FUN_020b2854.c
/* Set edge mask bits on room->edge_masks[edge_idx] when edge_idx is in [0, 3]. */
#include <psz_shop_ui.h>

void RoomMask_OrFlag(RoomNode *room, int edge_idx, u32 mask)
{
    if (edge_idx >= 0 && edge_idx < ROOM_EDGE_MASK_COUNT)
        room->edge_masks[edge_idx] |= mask;
}
