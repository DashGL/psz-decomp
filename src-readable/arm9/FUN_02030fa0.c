// FUN_02030fa0 - readable. matched: src/arm9/FUN_02030fa0.c
/* Destroy the wall, area, portal, and six mesh list children owned by a stage zone controller. */
#include <psz_stage_v4.h>

void StageZoneCtrl_ReleaseAll(StageZoneCtrlV4 *zone)
{
    s32 slot_idx;
    STAGE_V4_DELETE_MEMBER(zone, wall_mesh, NetWallMesh_DtorV4);
    STAGE_V4_DELETE_MEMBER(zone, area_mesh, NetAreaMesh_DtorV4);
    STAGE_V4_DELETE_MEMBER(zone, portal_ctrl, StagePortalCtrl_DtorV4);
    for (slot_idx = 0; slot_idx < STAGE_ZONE_MESH_SLOTS; slot_idx++)
        STAGE_V4_DELETE_MEMBER(zone, mesh_lists[slot_idx], NetMeshList_DtorV4);
}
