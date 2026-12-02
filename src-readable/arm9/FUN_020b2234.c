// FUN_020b2234 - readable. matched: src/arm9/FUN_020b2234.c
/* Copy a room coordinate record's X, Y, and room tag fields into the destination entry. */
#include <psz_ui_v2.h>

RoomCoordEntry *RoomCoordEntry_Copy(RoomCoordEntry *dst_entry, const RoomCoordEntry *src_entry)
{
    dst_entry->grid_x = src_entry->grid_x;
    dst_entry->grid_y = src_entry->grid_y;
    dst_entry->room_tag = src_entry->room_tag;
    return dst_entry;
}
