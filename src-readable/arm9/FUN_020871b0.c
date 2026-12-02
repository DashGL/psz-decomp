// FUN_020871b0 - readable. matched: src/arm9/FUN_020871b0.c
/* Clear all 100 item box entries in the save profile and reset both item count fields. */
#include <psz_gameplay_v2.h>

void SaveItemBox_Reset(SaveItemBox *item_box)
{
    s32 slot_idx;
    for (slot_idx = 0; slot_idx < SAVE_ITEM_BOX_SLOTS; slot_idx++)
        Gp2_ItemEntryClear(&item_box->entries[slot_idx]);
    item_box->item_count = 0;
    item_box->extra_count = 0;
}
