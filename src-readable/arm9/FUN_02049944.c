// FUN_02049944 - readable. matched: src/arm9/FUN_02049944.c
/* Set an effect node's frame duration and recompute its speed-scaled lifetime. */
#include <psz_stage_v3.h>

AuraFxDurationNodeV3 *AuraFxNode_SetDuration(AuraFxDurationNodeV3 *node, u32 duration_frames)
{
    node->duration_frames = duration_frames;
    node->base.scaled_lifetime = (node->duration_frames + AURA_FX_DURATION_PAD_FRAMES) * node->base.anim_speed;
    return node;
}
