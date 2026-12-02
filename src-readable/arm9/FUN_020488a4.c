// FUN_020488a4 - readable. matched: src/arm9/FUN_020488a4.c
/* Construct an aura beam effect node with zeroed velocity, reset motion work, and 6 default segments. */
#include <psz_stage_v4.h>

FxBeamNodeV4 *FxBeamNode_Ctor(FxBeamNodeV4 *node)
{
    TechEffectBase_CtorV4(node);
    STAGE_V4_ASSIGN_VTABLE(node->base.vtable, g_FxBeamNodeVtableV4);
    node->beam_id = STAGE_V4_HANDLE_NONE;
    vec3_set(&node->beam_vel, 0, 0, 0);
    node->param_a = 0;
    node->param_b = 0;
    node->param_c = 0;
    node->angle_a = 0;
    node->param_d = 0;
    node->param_e = 0;
    node->angle_b = 0;
    node->param_f = 0;
    node->param_g = 0;
    Col2DQueryWork_ResetV4(node->motion_work);
    node->active_flag = 1;
    node->segment_count = STAGE_FX_BEAM_DEFAULT_COUNT;
    node->state_x = 0;
    node->state_y = 0;
    node->state_z = 0;
    return node;
}
