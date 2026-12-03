// FUN_020bf014 - readable. matched: src/arm9/FUN_020bf014.c
/* Reassign a slot's group and move it between group lists when active. */
#include "psz_upper_v2.h"

void UpperGroup_SetSlotGroup(u32 group_table, UpperGroupSlot *slot, s32 new_group)
{
    if (new_group != slot->group) {
        u32 is_active;
        slot->group = UPPER2_TO_S8(new_group);
        is_active = !!slot->active;
        if (is_active) {
            UpperGroup_RemoveSlot(group_table, slot);
            UpperGroup_InsertSlot(group_table, new_group, slot);
        }
    }
}
