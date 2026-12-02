// FUN_0206e9dc - readable. matched: src/arm9/FUN_0206e9dc.c
/* Destroy the global LevelDataMgr singleton via vtable slot 1 and clear the pointer. */
#include <psz_field_ai.h>

extern LevelDataMgr *g_LevelDataMgr;

void LevelDataMgr_Destroy(void)
{
    LevelDataMgr *mgr = g_LevelDataMgr;

    if (mgr)
        FIELD_SAFE_DELETE_VIRTUAL(mgr, g_LevelDataMgr);
}
