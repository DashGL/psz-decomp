// FUN_02032444 - readable. matched: src/arm9/FUN_02032444.c
/* Add delta kills to block_idx in the kill tracker while a quest session is active. */
#include <psz_scene.h>

#ifdef __cplusplus
extern "C" {
#endif

extern QuestModeState g_QuestModeState;

int QuestManager_AddBlockKills(QuestManager *mgr, int block_idx, int delta)
{
    int session_active = QuestMode_IsSessionActive(g_QuestModeState);

    if (session_active)
        return KillTracker_AddBlockCount(mgr->kill_tracker, block_idx, delta);
    return 0;
}

#ifdef __cplusplus
}
#endif
