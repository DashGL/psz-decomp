// FUN_02037820 - readable. matched: src/arm9/FUN_02037820.c
/* Destroy a stage state host's owned state child via virtual slot 4 and free the host object. */
#include <psz_stage_v4.h>

StageStateHostV4 *StageStateHost_Delete(StageStateHostV4 *host)
{
    STAGE_V4_ASSIGN_VTABLE(host->vtable, g_StageStateHostVtableV4);
    STAGE_V4_DELETE_VT4(host, child_state);
    psz_delete(host);
    return host;
}
