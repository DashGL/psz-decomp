// FUN_02039534 - readable. matched: src/arm9/FUN_02039534.c
/* Copy a 16-byte PlayerEquipItem (4-byte tag + 3 data words) and return dest. */
#include <psz_player.h>

PlayerEquipItem *PlayerEquipItem_Copy(PlayerEquipItem *dest,
                                      const PlayerEquipItem *source)
{
    dest->tag = source->tag;
    dest->data = source->data;
    return dest;
}
