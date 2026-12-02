// FUN_02035060 - readable. matched: src/arm9/FUN_02035060.c
/* Invoke the collider manager destructor and return the collider manager pointer. */
#include <psz_stage_col.h>

ColliderMgr *ColliderMgr_DtorWrapper(ColliderMgr *col_mgr)
{
    ColliderMgr_Dtor(col_mgr);
    return col_mgr;
}
