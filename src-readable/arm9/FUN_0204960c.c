// FUN_0204960c - readable. matched: src/arm9/FUN_0204960c.c
/* Construct a collider-backed effect node with zeroed box collider and reset 2D motion workspace. */
#include <psz_stage_v4.h>

FxColliderNodeV4 *FxColliderNode_Ctor(FxColliderNodeV4 *node)
{
    TechEffectBase_CtorV4(node);
    STAGE_V4_ASSIGN_VTABLE(node->base.vtable, g_FxColliderNodeVtableV4);
    node->state_a = 0;
    node->state_b = 0;
    node->state_c = 0;
    node->rot_a = 0;
    node->rot_b = 0;
    node->rot_c = 0;
    node->scale_w = FX32_ONE;
    node->param_a = 0;
    node->param_b = 0;
    node->param_c = 0;
    node->param_d = 0;
    node->param_e = 0;
    node->angle_z = 0;
    node->col_handle = STAGE_V4_HANDLE_NONE;
    node->tail_a = 0;
    node->tail_b = 0;
    node->center_xz[0] = 0;
    node->center_xz[1] = 0;
    ColBox_InitV4(node->col_box, node->center_xz, 0, 0, 0);
    Col2DQueryWork_ResetV4(node->motion_work);
    return node;
}
