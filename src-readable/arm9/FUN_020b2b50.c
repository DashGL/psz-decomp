// FUN_020b2b50 - readable. matched: src/arm9/FUN_020b2b50.c
/* Invoke RoomList_ApplyTagAction on every unused, untagged branch room in source. */
#include <psz_shop_ui.h>

void RoomList_ProcessUntagged(void *handler_ctx, RoomSourceList *source)
{
    u32 total = source->count;
    u32 idx;

    for (idx = 0; idx < total; idx++) {
        RoomNode *room = RoomList_GetEntry(source, idx);

        if (room) {
            u8 flags = room->flags;

            if (ShopUi_HasFlagEnum(flags, ROOM_FLAG_BRANCH) &&
                !ShopUi_HasFlagEnum(flags, ROOM_FLAG_USED) &&
                room->tag == ROOM_TAG_NONE)
                RoomList_ApplyTagAction(handler_ctx, room);
        }
    }
}
