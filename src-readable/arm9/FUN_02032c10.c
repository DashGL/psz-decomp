// FUN_02032c10 - readable. matched: src/arm9/FUN_02032c10.c
/* Resolve the quest-mode portal AreaKey when a quest session is active, else empty key. */
#include <psz_scene.h>

#ifdef __cplusplus
extern "C" {
#endif

extern QuestModeState g_QuestModeState;

int AreaManager_GetQuestPortalKey(AreaKey *out_key, AreaManagerState *mgr, int portal_idx)
{
    int session_active = QuestMode_IsSessionActive(g_QuestModeState);

    if (session_active && mgr->map_data)
        return AreaMapData_GetQuestKey(out_key, mgr->map_data, portal_idx);
    return AreaKey_Ctor(out_key);
}

#ifdef __cplusplus
}
#endif
