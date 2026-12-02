// FUN_0207935c - readable. matched: src/arm9/FUN_0207935c.c
/* Reset all fields of a QuestTransitionState structure to their idle defaults. */
#include <psz_quest_data.h>

void QuestTransition_Reset(QuestTransitionState *trans)
{
    trans->next_quest_id = QUEST_TRANSITION_NONE;
    trans->dest_slot_a = QUEST_TRANSITION_NONE;
    trans->dest_slot_b = 0;
    trans->dest_slot_c = 0;
    trans->ready = 0;
}
