// FUN_020323fc - readable. matched: src/arm9/FUN_020323fc.c
/* Return total tracked enemy kills during an active quest session, or 0 otherwise. */
#include <psz_scene.h>

extern QuestModeState g_QuestModeState;

int QuestManager_GetKillTotal(QuestManager *mgr)
{
    if (QuestMode_IsSessionActive(g_QuestModeState))
        return KillTracker_GetTotal(mgr->kill_tracker);
    return 0;
}
