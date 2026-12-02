// FUN_02030ed0 - readable. matched: src/arm9/FUN_02030ed0.c
/* Release all stage zone meshes and track controller, clear the global script manager, and free it. */
#include <psz_stage_v4.h>

StageZoneCtrlV4 *StageZoneCtrl_Delete(StageZoneCtrlV4 *zone)
{
    STAGE_V4_ASSIGN_VTABLE(zone->vtable, g_StageZoneCtrlVtableV4);
    StageZoneCtrl_ReleaseAll(zone);
    STAGE_V4_DELETE_MEMBER(zone, track_ctrl, StageTrackCtrl_DtorV4);
    g_StageScriptMgrV4 = 0;
    psz_delete(zone);
    return zone;
}
