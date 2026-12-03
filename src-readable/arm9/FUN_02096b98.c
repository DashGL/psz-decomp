// FUN_02096b98 - readable. matched: src/arm9/FUN_02096b98.c
/* Spawn story-mode NPC allies whose scene progress window includes the current save progress value. */
#include <psz_ui_v7.h>

void NpcPartyMgr_SpawnStoryAllies(void *party_mgr)
{
    StorySceneDesc *scene_desc = StageSync_GetSceneDesc(StageSync_GetInstance());

    if (scene_desc) {
        s32 story_prog = 0;
        StoryAllyEntry *ally_list;

        if (SaveData_IsLoaded(SaveData_GetMgr()))
            story_prog = SaveData_GetProgressBlock(SaveData_GetMgr())->story_progress;
        ally_list = scene_desc->ally_entries;
        if (ally_list) {
            u32 entry_cnt = scene_desc->ally_entry_count;
            u32 entry_idx;

            for (entry_idx = 0; entry_idx < entry_cnt; entry_idx++) {
                StoryAllyEntry *entry = &ally_list[entry_idx];
                if (UIV7_FLAG_BOOL(UIV7_FLAG_BOOL(ally_list[entry_idx].min_progress < 0 || ally_list[entry_idx].min_progress <= story_prog) &&
                                   UIV7_FLAG_BOOL(entry->max_progress < 0 || story_prog <= entry->max_progress))) {
                    s32 key_idx;
                    for (key_idx = 0; key_idx < 3; key_idx++) {
                        s32 ally_key = entry->ally_keys[key_idx];
                        if (ally_key >= 0 && ally_key < NPC_STORY_KEY_MAX)
                            NpcPartyMgr_SpawnAllyByKey(party_mgr, ally_key);
                    }
                }
            }
        }
    }
}
