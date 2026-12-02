// FUN_0207836c - readable. matched: src/arm9/FUN_0207836c.c
/* Initialize save-data and global quest mode state for a newly accepted quest descriptor. */
#include <psz_quest_data.h>

int QuestMode_BeginQuest(u16 *quest_desc)
{
    QuestSaveData *save_data;

    StoryFlags_ClearSession(1);
    save_data = SaveMgr_GetActiveSave(SaveMgr_GetInstance());
    save_data->quest_progress = 0;
    save_data->active_quest_code = *quest_desc;
    QuestMode_Reset(&save_data->quest_mode);
    QuestMode_ApplyDesc(&g_QuestModeStateAlias, quest_desc);
    StoryFlags_TriggerEvent(0);
    return 1;
}
