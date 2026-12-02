// FUN_02032420 - readable. matched: src/arm9/FUN_02032420.c
/* Return the tracked kill count for block_idx while a quest session is active. */
#include <psz_scene.h>

#ifdef __cplusplus
extern "C" {
#endif

extern QuestModeState g_QuestModeState;

int QuestManager_GetBlockKills(QuestManager *mgr, int block_idx)
{
    int session_active = QuestMode_IsSessionActive(g_QuestModeState);

    if (session_active)
        return KillTracker_GetBlockCount(mgr->kill_tracker, block_idx);
    return 0;
}

#ifdef __cplusplus
}
#endif
