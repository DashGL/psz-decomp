// FUN_0209ecf0 - readable. matched: src/arm9/FUN_0209ecf0.c
/* Copy the two signed halfword fields of a world-FX slot key. */
#include <psz_ui_v3.h>

void WorldFxKey_Copy(WorldFxSlotKey *dst, const WorldFxSlotKey *src)
{
    dst->group_id = src->group_id;
    dst->slot_index = src->slot_index;
}
