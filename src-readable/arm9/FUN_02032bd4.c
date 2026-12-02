// FUN_02032bd4 - readable. matched: src/arm9/FUN_02032bd4.c
/* Return AreaMapData::room_count when a quest session is active and map_data exists. */
#include <psz_scene.h>

#ifdef __cplusplus
extern "C" {
#endif

extern QuestModeState g_QuestModeState;

int AreaManager_GetRoomCount(AreaManagerState *mgr)
{
    int session_active = QuestMode_IsSessionActive(g_QuestModeState);

    if (session_active && mgr->map_data)
        return mgr->map_data->room_count;
    return 0;
}

#ifdef __cplusplus
}
#endif
