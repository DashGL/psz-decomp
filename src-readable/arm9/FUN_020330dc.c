// FUN_020330dc - readable. matched: src/arm9/FUN_020330dc.c
/* Return 1 when an active story-mode quest session is on chapter 7, else 0. */
#include <psz_stage_col.h>

#ifdef __cplusplus
extern "C" {
#endif

int StageQuest_IsStoryChapter7(void)
{
    int is_active = STAGE_BOOL(g_StageQuestCtx.session_id >= 0);
    if (is_active && g_StageQuestCtx.mode == STAGE_QUEST_MODE_STORY) {
        StageQuestProgress *progress = StageQuest_GetSlot1Prog(StageQuest_GetMgr());
        if (progress && progress->chapter_id == STAGE_QUEST_CHAPTER_7)
            return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
