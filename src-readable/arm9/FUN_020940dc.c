// FUN_020940dc - readable. matched: src/arm9/FUN_020940dc.c
/* Initialize the default quest exit entry and trigger the quest intro rule event at coordinate 0. */
#include <psz_ui_v4.h>

s32 QuestRoute_StartIntroEvent(void)
{
    QuestCoord start_coord;
    s32 entry_id = QuestExit_GetDefaultId();

    QuestMgr_InitEntry(QuestMgr_GetInstance(), entry_id, 0, 0, 0);
    QuestCoord_Set(&start_coord, 0, 0, 0);
    if (QuestRoute_TriggerRuleEvent(QUEST_RULE_KIND_INTRO, start_coord.stage_idx, &start_coord, 0, 0))
        return 1;
    return 0;
}
