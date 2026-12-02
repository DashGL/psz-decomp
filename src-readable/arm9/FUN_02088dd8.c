// FUN_02088dd8 - readable. matched: src/arm9/FUN_02088dd8.c
/* Back up the current item record, install a new record, and store its two metadata words. */
#include <psz_net_ext.h>

void ItemInfoSlot_CopyAndSetMeta(ItemInfoSlot *slot, ItemInfoCopyRec *incoming, u32 meta_a, u32 meta_b)
{
    BattleItemEntry_Copy(slot->prev_rec, slot);
    slot->tag = incoming->tag;
    slot->words = incoming->words;
    slot->meta_a = meta_a;
    slot->meta_b = meta_b;
}
