// FUN_02079388 - readable. matched: src/arm9/FUN_02079388.c
/* Store dest_slot_a in the global quest transition state. */
#include <psz_quest_data.h>

void QuestTransition_SetDestSlotA(int val)
{
    g_QuestTransitionAlias.dest_slot_a = val;
}
