// FUN_02078cec - readable. matched: src/arm9/FUN_02078cec.c
/* Test whether bit_idx (0..5) is set in party slot slot_idx's quest sync flags. */
#include <psz_quest_data.h>

int PartyQuestFlags_TestBit(int slot_idx, int bit_idx)
{
    if (bit_idx >= 0 && bit_idx < QUEST_PARTY_FLAG_BIT_MAX &&
        slot_idx >= 0 && slot_idx < QUEST_PARTY_MAX) {
        u32 flags_word = g_PartyQuestFlags[slot_idx];
        return QuestParty_TestFlagBitInt(flags_word, bit_idx);
    }
    return 0;
}
