// FUN_020b23d4 - readable. matched: src/arm9/FUN_020b23d4.c
/* Return table->slots[room_idx] when room_idx is in [0, 19], otherwise NULL. */
#include <psz_shop_ui.h>

RoomNode *RoomTable_Get(const RoomTable *table, int room_idx)
{
    if (room_idx >= 0 && room_idx < ROOM_TABLE_CAPACITY)
        return table->slots[room_idx];
    return 0;
}
