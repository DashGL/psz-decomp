// FUN_02078d74 - readable. matched: src/arm9/FUN_02078d74.c
/* Register a quest object pointer in one of the four global quest slots if vacant. */
#include <psz_gameplay_v3.h>

void QuestReg_BindSlot(void *quest_obj, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < QUEST_REG_SLOT_COUNT && !g_QuestRegSlots[slot_idx])
        g_QuestRegSlots[slot_idx] = quest_obj;
}
