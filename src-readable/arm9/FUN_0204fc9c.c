// FUN_0204fc9c - readable. matched: src/arm9/FUN_0204fc9c.c
/* Release the collider handle owned by a Mag effect node and run base destruction. */
#include <psz_stage_v3.h>

MagEffectNodeV3 *MagEffectNode_Dtor(MagEffectNodeV3 *node)
{
    s32 col_id;
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_MagEffectNodeVtableV3);
    col_id = node->col_handle;
    if (col_id != STAGE_V3_HANDLE_NONE) {
        ColliderMgr_ReleaseHandleV3(ColliderMgr_GetInstanceV3(), col_id);
        node->col_handle = STAGE_V3_HANDLE_NONE;
    }
    AuraFxBase_Dtor(&node->base);
    return node;
}
