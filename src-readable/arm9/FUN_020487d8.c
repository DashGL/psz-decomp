// FUN_020487d8 - readable. matched: src/arm9/FUN_020487d8.c
/* Initialize a layer effect node's Z roll angle, doubled uniform scale, and starting alpha value. */
#include <psz_stage_v4.h>

void FxLayerNode_InitScaleAndAngle(AuraFxDerivedV4 *node)
{
    u32 roll_angle;
    VecFx32 new_scale;
    if (node->sub_f)
        roll_angle = STAGE_ANGLE_HALF_CIRCLE;
    else
        roll_angle = STAGE_V4_DIV_ANGLE_THIRD(node->sub_d);
    node->base.rot_z = roll_angle;
    Effect_UpdateRotMtxV4(node);
    node->sub_a = node->base.scale.x;
    node->sub_b = node->sub_a << 1;
    node->sub_c = STAGE_FX_LAYER_DEFAULT_ALPHA;
    roll_angle = node->sub_b;
    vec3_set(&new_scale, roll_angle, roll_angle, roll_angle);
    node->base.scale = new_scale;
    if (node->base.model_obj)
        node->base.alpha_val = node->sub_c;
}
