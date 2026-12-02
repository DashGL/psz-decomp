// FUN_020793bc - readable. matched: src/arm9/FUN_020793bc.c
/* Store the next quest identifier in the global quest transition state. */
#include <psz_quest_data.h>

void QuestTransition_SetNextQuest(int val)
{
    g_QuestTransition.next_quest_id = val;
}
