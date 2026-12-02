// FUN_0203955c - readable. matched: src/arm9/FUN_0203955c.c
/* Reset a PlayerEquipItem to the empty sentinel (0xff tag, zeroed words). */
#include <psz_player.h>

PlayerEquipItem *PlayerEquipItem_Clear(PlayerEquipItem *item)
{
    int idx;

    item->tag.bytes[0] = PLAYER_EQUIP_TAG_EMPTY;
    item->tag.bytes[1] = PLAYER_EQUIP_TAG_EMPTY;
    item->tag.bytes[2] = PLAYER_EQUIP_TAG_EMPTY;
    item->tag.bytes[3] = PLAYER_EQUIP_TAG_EMPTY;
    for (idx = 0; idx < PLAYER_EQUIP_WORD_COUNT; idx++)
        item->data.words[idx] = 0;
    return item;
}
