// FUN_0206e8c0 - readable. matched: src/arm9/FUN_0206e8c0.c
/* Release the loaded level table on the global LevelDataMgr singleton if present. */
#include <psz_field_ai.h>

extern LevelDataMgr *g_LevelDataMgr;

int LevelDataMgr_ReleaseTable(void)
{
    LevelDataMgr *mgr = g_LevelDataMgr;

    if (mgr) {
        if (mgr->table.entry_ptr)
            LevelTableBuf_Release(&mgr->table);
        return 1;
    }
    return 0;
}
