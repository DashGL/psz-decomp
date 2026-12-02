// FUN_020302f8 - readable. matched: src/arm9/FUN_020302f8.c
/* Tear down a stage collider host's box, trigger, and banner children and run base cleanup. */
#include <psz_stage_v4.h>

StageColliderHostV4 *StageColliderHost_Dtor(StageColliderHostV4 *host)
{
    STAGE_V4_ASSIGN_VTABLE(host->vtable, g_StageColliderHostVtableV4);
    STAGE_V4_DELETE_MEMBER(host, col_box, ColliderBox_DtorV4);
    STAGE_V4_DELETE_MEMBER(host, col_trigger, ColliderTrigger_DtorV4);
    STAGE_V4_DELETE_MEMBER(host, banner, StageBanner_DtorWrapperV4);
    StageColliderHost_BaseDtorV4(host);
    return host;
}
