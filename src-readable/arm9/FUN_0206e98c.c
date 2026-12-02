// FUN_0206e98c - readable. matched: src/arm9/FUN_0206e98c.c
/* Copy the eight-byte level parameter block from the global LevelDataMgr if present. */
#include <psz_field_ai.h>

extern LevelDataMgr *g_LevelDataMgr;

int LevelDataMgr_CopyParam8(s8 *out_params)
{
    LevelDataMgr *mgr = g_LevelDataMgr;

    if (mgr) {
        LevelParam_Copy8(out_params, mgr->param_bytes);
        return 1;
    }
    return 0;
}
