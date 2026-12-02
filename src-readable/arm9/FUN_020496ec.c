// FUN_020496ec - readable. matched: src/arm9/FUN_020496ec.c
/* Release the collider handle owned by a collider effect node, tear down, and free it. */
#include <psz_stage_v3.h>

FxColliderNodeV3 *FxColliderNode_Delete(FxColliderNodeV3 *node)
{
    s32 col_id;
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_FxColliderNodeVtableV3);
    col_id = node->col_handle;
    if (col_id != STAGE_V3_HANDLE_NONE) {
        ColliderMgr_ReleaseHandleV3(ColliderMgr_GetInstanceV3(), col_id);
        node->col_handle = STAGE_V3_HANDLE_NONE;
    }
    AuraFxBase_Dtor(&node->base);
    psz_delete(node);
    return node;
}
