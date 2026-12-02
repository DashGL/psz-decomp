// FUN_020b24f0 - readable. matched: src/arm9/FUN_020b24f0.c
/* Collect expandable room IDs from source into list and mark locked/branch flags. */
#include <psz_shop_ui.h>

RoomExpandList *RoomExpandList_Collect(RoomExpandList *list, RoomSourceList *source)
{
    int slot_idx;
    u32 src_idx;
    u32 limit;

    list->count = 0;
    list->max_branches = 0;
    for (slot_idx = 0; slot_idx < ROOM_EXPAND_MAX_ITEMS; slot_idx++)
        list->room_ids[slot_idx] = ROOM_TAG_NONE;
    limit = source->count;
    if (limit > ROOM_EXPAND_LIMIT_MAX)
        limit = ROOM_EXPAND_LIMIT_MAX;
    else if (limit < ROOM_EXPAND_LIMIT_MIN)
        limit = ROOM_EXPAND_LIMIT_MIN;
    list->max_branches = limit - ROOM_EXPAND_LIMIT_MIN;
    for (src_idx = 0; src_idx < limit; src_idx++) {
        RoomNode *room = RoomList_GetEntry(source, src_idx);

        if (room) {
            if (ShopUi_BoolEnum(room->flags & ROOM_FLAG_LOCKED))
                room->flags |= ROOM_FLAG_MARKED;
            else if (room->kind == ROOM_KIND_EXPANDABLE && list->count < ROOM_EXPAND_MAX_ITEMS) {
                room->flags |= ROOM_FLAG_BRANCH;
                list->room_ids[list->count] = room->room_id;
                ++list->count;
            }
        }
    }
    return list;
}
