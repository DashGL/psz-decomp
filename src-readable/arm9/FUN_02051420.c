// FUN_02051420 - readable. matched: src/arm9/FUN_02051420.c
/* Return an animation entry's zero-based index within its owning group, or ~0u if missing. */
#include <psz_gameplay_v4.h>

u32 AnimGroup_GetLocalEntryIndex(AnimGroupTable *table, s32 entry_idx)
{
    AnimEntryRec *entry = Gp4_AnimGroupFindEntry(table, entry_idx);

    if (entry) {
        s32 group_id = entry->group_idx;
        AnimGroupRec *group = &table->groups[group_id];
        s32 first_entry = group->first_entry;
        u32 group_base = GP4_PTR_ADD_SHIFT3(table->entries, first_entry);
        return GP4_PTR_DIFF_SHIFT3(entry, group_base);
    }
    return ANIM_ENTRY_INDEX_NONE;
}
