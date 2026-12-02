// FUN_020330c4 - readable. matched: src/arm9/FUN_020330c4.c
/* Return 1 if bit 3 of the global stage quest flags halfword is set, else 0. */
#include <psz_stage_col.h>

int StageQuest_IsFlagBit3Set(void)
{
    return (g_StageQuestFlags & STAGE_QUEST_BIT3_MASK) != 0;
}
