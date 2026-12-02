// FUN_02040284 - readable. matched: src/arm9/FUN_02040284.c
/* Destroy the stage sub-manager's virtual child (vtable slot 1) and free its array buffer. */
#include <psz_stage_v2.h>

void StageSubMgr_ReleaseChild(StageSubMgrV2 *mgr)
{
    StageV2VtableObj *child_obj = mgr->child;
    STAGE_V2_SAFE_DELETE_VT1(child_obj, mgr->child);
    StageSubMgr_FreeArray(mgr);
}
