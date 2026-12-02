// FUN_020b2afc - readable. matched: src/arm9/FUN_020b2afc.c
/* Assign tag_val to the first unused branch room with sub_count == 0 in source. */
#include <psz_shop_ui.h>

void RoomList_AssignFirstTag(void *unused_ctx, RoomSourceList *source, int tag_val)
{
    u32 idx;
    u32 total;

    if (tag_val == ROOM_TAG_NONE)
        return;
    total = source->count;
    for (idx = 0; idx < total; idx++) {
        RoomNode *room = RoomList_GetEntry(source, idx);

        if (room) {
            u8 flags = room->flags;

            if (ShopUi_HasFlagEnum(flags, ROOM_FLAG_BRANCH) &&
                !ShopUi_HasFlagEnum(flags, ROOM_FLAG_USED) &&
                room->sub_count == 0) {
                room->tag = tag_val;
                return;
            }
        }
    }
}
