// FUN_0203a1fc - readable. matched: src/arm9/FUN_0203a1fc.c
/* Return 1 when a PlayerEquipItem holds the empty 0xffffffff tag and all-zero words. */
#include <psz_player.h>

int PlayerEquipItem_IsEmpty(const PlayerEquipItem *item)
{
    u32 word_sum = 0;
    PlayerEquipTag tag;
    int idx;
    int is_tag_empty;

    for (idx = 0; idx < PLAYER_EQUIP_WORD_COUNT; idx++)
        word_sum += item->data.words[idx];
    tag = item->tag;
    is_tag_empty = PlayerEquipTag_IsEmpty(tag);
    return is_tag_empty && word_sum == 0;
}
