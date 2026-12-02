// FUN_020779b0 - readable. matched: src/arm9/FUN_020779b0.c
/* Copy active action palette entries and their packed bitfields from source to destination. */
#include <psz_gameplay_v5.h>

void ActionPalette_CopySlots(ActionPaletteDst *dst_pal, ActionPaletteSrc *src_pal)
{
    s32 entry_idx;
    s32 param_idx;

    dst_pal->count = src_pal->count;
    for (entry_idx = 0; entry_idx < src_pal->count; entry_idx++) {
        dst_pal->entries[entry_idx].icon_id = src_pal->entries[entry_idx].icon_id;
        dst_pal->entries[entry_idx].action_id = src_pal->entries[entry_idx].action_id;
        dst_pal->entries[entry_idx].category = src_pal->entries[entry_idx].category;
        dst_pal->entries[entry_idx].level = src_pal->entries[entry_idx].level;
        dst_pal->entries[entry_idx].target_mode = src_pal->entries[entry_idx].target_mode;
        dst_pal->entries[entry_idx].cost = src_pal->entries[entry_idx].cost;
        for (param_idx = 0; param_idx < 2; param_idx++)
            dst_pal->entries[entry_idx].params[param_idx] = src_pal->entries[entry_idx].params[param_idx];
    }
}
