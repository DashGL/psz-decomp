// FUN_02030358 - readable. matched: src/arm9/FUN_02030358.c
/* Tear down a stage collider host's owned children, run base cleanup, and free it. */
#include <psz_stage_v4.h>

StageColliderHostV4 *StageColliderHost_Delete(StageColliderHostV4 *host)
{
    STAGE_V4_ASSIGN_VTABLE(host->vtable, g_StageColliderHostVtableV4);
    STAGE_V4_DELETE_MEMBER(host, col_box, ColliderBox_DtorV4);
    STAGE_V4_DELETE_MEMBER(host, col_trigger, ColliderTrigger_DtorV4);
    STAGE_V4_DELETE_MEMBER(host, banner, StageBanner_DtorWrapperV4);
    StageColliderHost_BaseDtorV4(host);
    psz_delete(host);
    return host;
}
