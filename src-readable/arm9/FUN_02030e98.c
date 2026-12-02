// FUN_02030e98 - readable. matched: src/arm9/FUN_02030e98.c
/* Release all stage zone meshes and track controller, then clear the global script manager pointer. */
#include <psz_stage_v4.h>

StageZoneCtrlV4 *StageZoneCtrl_Dtor(StageZoneCtrlV4 *zone)
{
    STAGE_V4_ASSIGN_VTABLE(zone->vtable, g_StageZoneCtrlVtableV4);
    StageZoneCtrl_ReleaseAll(zone);
    STAGE_V4_DELETE_MEMBER(zone, track_ctrl, StageTrackCtrl_DtorV4);
    g_StageScriptMgrV4 = 0;
    return zone;
}
