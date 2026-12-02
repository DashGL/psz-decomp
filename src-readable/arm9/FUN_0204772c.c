// FUN_0204772c - readable. matched: src/arm9/FUN_0204772c.c
/* Construct a sound-enabled effect node and initialize its 2D circle collider and hit proxy. */
#include <psz_stage_v4.h>

FxSoundNodeV4 *FxSoundNode_Ctor(FxSoundNodeV4 *node)
{
    fx32 center_xz[2];
    TechEffectBase_CtorV4(node);
    STAGE_V4_ASSIGN_VTABLE(node->base.vtable, g_FxSoundNodeVtableV4);
    node->state_a = 0;
    node->state_b = 0;
    node->state_c = 0;
    node->sound_handle = STAGE_V4_HANDLE_NONE;
    center_xz[0] = node->base.pos.x;
    center_xz[1] = node->base.pos.z;
    ColCircle_InitV4(node->col_circle, center_xz, STAGE_FX_COL_INIT_RADIUS);
    Col2DQueryWork_ResetV4(node->col_query_work);
    TechHitProxy_BindColliderV4(node->hit_proxy, node->col_circle);
    node->query_scale = FX32_ONE;
    return node;
}
