// FUN_020eb4c8 - readable. matched: src/arm9/FUN_020eb4c8.c
/* Static initializer: construct global quest event, trigger, sync, and element records. */
#include "psz_upper_v4.h"

void StaticInit_QuestSyncGlobals(void)
{
    Upper4_QuestEventRecord_Init(g_StaticQuestEventRecord);
    Upper4_QuestTriggerCoord_Init(g_StaticQuestTriggerCoord);
    Upper4_QuestSyncDesc_Init(g_StaticQuestSyncDesc);
    Upper4_ConstructArray(g_StaticQuestElemArray, STATIC_QUEST_ARRAY_STRIDE,
                          STATIC_QUEST_ARRAY_COUNT, g_StaticQuestElemCtor, 0);
}
