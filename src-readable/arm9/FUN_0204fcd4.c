// FUN_0204fcd4 - readable. matched: src/arm9/FUN_0204fcd4.c
/* Release the collider handle owned by a Mag effect node, run base destruction, and free it. */
#include <psz_stage_v3.h>

MagEffectNodeV3 *MagEffectNode_Delete(MagEffectNodeV3 *node)
{
    s32 col_id;
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_MagEffectNodeVtableV3);
    col_id = node->col_handle;
    if (col_id != STAGE_V3_HANDLE_NONE) {
        ColliderMgr_ReleaseHandleV3(ColliderMgr_GetInstanceV3(), col_id);
        node->col_handle = STAGE_V3_HANDLE_NONE;
    }
    AuraFxBase_Dtor(&node->base);
    psz_delete(node);
    return node;
}
