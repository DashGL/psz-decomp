// FUN_020329e8 - readable. matched: src/arm9/FUN_020329e8.c
/* Update story progress bits, mark area exit locked, and reset warp state. */
#include <psz_scene.h>

extern u16 g_StoryFlags;

void AreaManager_LockExitOnClear(AreaManagerState *mgr)
{
    u32 flag_set;

    g_StoryFlags &= ~STORY_FLAG_BIT_32;
    flag_set = StoryFlags_HasBit(g_StoryFlags, STORY_FLAG_BIT_4);
    if (flag_set) {
        g_StoryFlags &= ~STORY_FLAG_BIT_4;
        g_StoryFlags |= STORY_FLAG_BIT_8;
    }
    flag_set = StoryFlags_HasBit(g_StoryFlags, STORY_FLAG_BIT_16);
    if (flag_set) {
        StoryFlags_TriggerEvent(2);
        g_StoryFlags &= ~STORY_FLAG_BIT_16;
    }
    mgr->area_flags |= AREA_FLAG_EXIT_LOCKED;
    AreaWarpState_Reset(&mgr->warp);
}
