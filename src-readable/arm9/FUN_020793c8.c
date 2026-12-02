// FUN_020793c8 - readable. matched: src/arm9/FUN_020793c8.c
/* Store dest_slot_b in the global quest transition state. */
#include <psz_quest_data.h>

void QuestTransition_SetDestSlotB(int val)
{
    g_QuestTransitionAlias.dest_slot_b = val;
}
