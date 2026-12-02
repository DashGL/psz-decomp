// FUN_020793a0 - readable. matched: src/arm9/FUN_020793a0.c
/* Store dest_slot_c in the global quest transition state. */
#include <psz_quest_data.h>

void QuestTransition_SetDestSlotC(int val)
{
    g_QuestTransitionAlias.dest_slot_c = val;
}
