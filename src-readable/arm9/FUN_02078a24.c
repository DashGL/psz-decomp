// FUN_02078a24 - readable. matched: src/arm9/FUN_02078a24.c
/* Store the quest sync flag word for a valid party slot index (0..3). */
#include <psz_quest_data.h>

void PartyQuestFlags_Set(int slot_idx, u32 *flags_ptr)
{
    if (slot_idx >= 0 && slot_idx < QUEST_PARTY_MAX)
        g_PartyQuestFlagsAlias[slot_idx] = *flags_ptr;
}
