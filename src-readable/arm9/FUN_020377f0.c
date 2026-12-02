// FUN_020377f0 - readable. matched: src/arm9/FUN_020377f0.c
/* Reset a stage state host's vtable and destroy its owned state child via virtual slot 4. */
#include <psz_stage_v4.h>

StageStateHostV4 *StageStateHost_DtorA(StageStateHostV4 *host)
{
    STAGE_V4_ASSIGN_VTABLE(host->vtable, g_StageStateHostVtableV4);
    STAGE_V4_DELETE_VT4(host, child_state);
    return host;
}
