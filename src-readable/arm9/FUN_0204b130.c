// FUN_0204b130 - readable. matched: src/arm9/FUN_0204b130.c
/* Base destructor invoked by derived aura effect nodes to detach hooks and unlink. */
#include <psz_stage_v3.h>

AuraFxBaseV3 *AuraFxBase_Dtor(AuraFxBaseV3 *node)
{
    AuraFxDestroyCb on_destroy;
    STAGE_V3_ASSIGN_VTABLE(node->vtable, g_AuraFxBaseVtableV3);
    on_destroy = node->destroy_cb;
    if (on_destroy)
        on_destroy(node->destroy_arg0, node->destroy_arg1);
    if (node->model_obj) {
        SceneRenderObj_SetPreDrawCbV3(node->model_obj, 0);
        SceneRenderObj_SetPreDrawArgV3(node->model_obj, 0);
    }
    AuraFxBase_CleanupSubV3(node);
    if (STAGE_V3_IS_WEAPON_ARCHIVE_OWNER(node)) {
        WeaponArchive_ClearState();
        WeaponArchive_ReleaseV3();
    }
    AuraFxMgr_RemoveNodeV3(AuraFxMgr_GetInstanceV3(), node);
    return node;
}
