// FUN_020478ec - readable. matched: src/arm9/FUN_020478ec.c
/* Reset sound handle, bind collider proxy, and allocate a layer-0 collider handle. */
#include <psz_stage_v3.h>

void FxSoundNode_BindCollider(FxSoundColorNodeV3 *node, FxColliderSourceV3 *src, void *arg_b, void *arg_c)
{
    FxSoundNode_StopHandleV3(node);
    TechHitProxy_BindColliderV3(node->col_proxy, &src->collider_desc);
    node->col_handle = ColliderMgr_AllocHandleV3(ColliderMgr_GetInstanceV3(), src, 1, arg_b, arg_c);
    ColliderMgr_SetLayerV3(ColliderMgr_GetInstanceV3(), node->col_handle, 0);
}
