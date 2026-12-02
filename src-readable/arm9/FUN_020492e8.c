// FUN_020492e8 - readable. matched: src/arm9/FUN_020492e8.c
/* Update an aura effect node's animation speed when its speed-lock flag is clear. */
#include <psz_stage_v3.h>

AuraFxBaseV3 *AuraFxNode_SetAnimSpeed(AuraFxBaseV3 *node, u32 anim_speed)
{
    if (!(node->flags & AURA_FX_FLAG_SPEED_LOCKED))
        node->anim_speed = anim_speed;
    return node;
}
