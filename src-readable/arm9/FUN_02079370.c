// FUN_02079370 - readable. matched: src/arm9/FUN_02079370.c
/* Mark the global quest transition state as ready. */
#include <psz_quest_data.h>

void QuestTransition_MarkReady(void)
{
    g_QuestTransitionAlias.ready = 1;
}
