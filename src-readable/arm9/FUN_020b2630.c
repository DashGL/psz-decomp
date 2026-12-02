// FUN_020b2630 - readable. matched: src/arm9/FUN_020b2630.c
/* Return list->room_ids[elem_idx] when in range, otherwise -1. */
#include <psz_shop_ui.h>

int RoomExpandList_GetAt(const RoomExpandList *list, int elem_idx)
{
    if (elem_idx >= 0 && elem_idx < list->count)
        return list->room_ids[elem_idx];
    return ROOM_TAG_NONE;
}
