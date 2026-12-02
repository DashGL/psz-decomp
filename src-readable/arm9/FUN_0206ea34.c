// FUN_0206ea34 - readable. matched: src/arm9/FUN_0206ea34.c
/* Run the non-deleting LevelDataMgr destructor and release both global and embedded tables. */
#include <psz_field_ai.h>

extern LevelDataMgrVtable g_LevelDataMgrVtable[];

LevelDataMgr *LevelDataMgr_Dtor(LevelDataMgr *mgr)
{
    mgr->vtable = g_LevelDataMgrVtable;
    LevelDataMgr_ReleaseTable();
    LevelTableBuf_Release(&mgr->table);
    return mgr;
}
