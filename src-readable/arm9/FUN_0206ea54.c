// FUN_0206ea54 - readable. matched: src/arm9/FUN_0206ea54.c
/* Run the deleting LevelDataMgr destructor and free the singleton allocation. */
#include <psz_field_ai.h>

extern LevelDataMgrVtable g_LevelDataMgrVtable[];

LevelDataMgr *LevelDataMgr_Delete(LevelDataMgr *mgr)
{
    mgr->vtable = g_LevelDataMgrVtable;
    LevelDataMgr_ReleaseTable();
    LevelTableBuf_Release(&mgr->table);
    psz_delete(mgr);
    return mgr;
}
