// FUN_020303bc - readable. matched: src/arm9/FUN_020303bc.c
/* Tear down a stage collider host's trigger, box, and banner children, then clean the base object. */
#include <psz_stage_v5.h>

StageColliderHostV5 *StageColliderHost_BaseDtorV5(StageColliderHostV5 *host)
{
    STAGE_V5_ASSIGN_VTABLE(host->vtable, g_StageColliderHostVtableV5);
    STAGE_V5_DELETE_MEMBER(host, col_trigger, ColliderTrigger_DtorV5);
    STAGE_V5_DELETE_MEMBER(host, col_box, ColliderBox_DtorV5);
    STAGE_V5_DELETE_MEMBER(host, banner, StageBanner_DtorV5);
    StageColliderHost_CleanBaseV5(host);
    return host;
}
