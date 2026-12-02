// FUN_020324c8 - readable. matched: src/arm9/FUN_020324c8.c
/* Construct an AreaManagerState, register g_AreaManager, and allocate AreaMapData. */
#include <psz_scene.h>

extern AreaManagerState *g_AreaManager;

AreaManagerState *AreaManager_Ctor(AreaManagerState *mgr)
{
    AreaMapData *map_data;

    mgr->map_data = 0;
    mgr->area_flags = 0;
    mgr->state_timer = 0;
    AreaCoord_Ctor(&mgr->coord_a);
    AreaCoord_Ctor(&mgr->coord_b);
    AreaCoord_Ctor(AreaMgr_CurrCoordPtr(mgr));
    AreaCoord_Ctor(&mgr->prev_coord);
    mgr->active_portal_idx = AREA_ID_INVALID;
    mgr->active_spawn_idx = AREA_ID_INVALID;
    AreaKey_Ctor(&mgr->curr_key);
    AreaTrans_Ctor(&mgr->curr_trans);
    AreaKey_Ctor(&mgr->next_key);
    AreaTrans_Ctor(&mgr->next_trans);
    mgr->transition_state = 0;
    mgr->warp._unk00 = 0;
    AreaWarpState_Reset(&mgr->warp);
    g_AreaManager = mgr;
    map_data = psz_new(AREA_MAP_DATA_BYTES);
    if (map_data)
        map_data = AreaMapData_Ctor(map_data);
    mgr->map_data = map_data;
    return mgr;
}
