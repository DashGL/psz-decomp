// FUN_02076e78 - readable. matched: src/arm9/FUN_02076e78.c
/* Construct a type-1 field warp/marker object and register its position and angle with the stage map. */
#include <psz_game_v6.h>

G6FieldWarpObj *FieldWarp_Ctor(G6FieldWarpObj *warp, void *source_desc)
{
    void *map_mgr;
    VecFx32 marker_pos;
    VecFx32 warp_pos;

    FieldObj_BaseCtor(warp, source_desc, 1);
    warp->vtable_main = g_FieldWarpVtblMain;
    warp->params = warp->source->param_ptr;
    map_mgr = g_FieldMapMgr;
    if (map_mgr) {
        if (StageData_CheckMarkerFlag(g_FieldDataMgr, warp->params->marker_id)) {
            FieldObj_GetWorldPos(&marker_pos, warp);
            StageMap_RegisterMarker(map_mgr, &marker_pos, warp->source->warp_angle);
        }
        if (warp->params->marker_id == 0) {
            FieldObj_GetWorldPos(&warp_pos, warp);
            StageMap_RegisterWarp(map_mgr, &warp_pos, warp->source->warp_angle);
        }
    }
    return warp;
}
