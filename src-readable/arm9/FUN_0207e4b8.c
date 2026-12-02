// FUN_0207e4b8 - readable. matched: src/arm9/FUN_0207e4b8.c
/* Initialize a kind-33 billboard burst effect with randomized target scale and raised Y position. */
#include <psz_menu_sys.h>

void TechFx33Burst_Init(TechFx33Burst *burst, void *request, s32 table_idx)
{
    fx32 base_scale, scale_range;
    VecFx32 zero_scale, lifted_pos;
    TechEffectBase_InitFromReq(burst, request, 0);
    base_scale = FX32_ONE;
    scale_range = 0;
    if (table_idx >= 0 && table_idx < TECH_BURST_INDEX_COUNT) {
        base_scale = (g_BurstScaleBaseTable[table_idx] << FX32_SHIFT) / TECH_BURST_SCALE_DIV;
        scale_range = (g_BurstScaleRangeTable[table_idx] << FX32_SHIFT) / TECH_BURST_SCALE_DIV;
    }
    burst->base.duration = TECH_BURST_DURATION_MUL * burst->base.frame_step;
    burst->fade_step = TECH_BURST_FADE_STEP;
    burst->base.alpha = TECH_ALPHA_MAX;
    burst->target_scale = base_scale + TechLcg_NextRange(&g_TechBurstLcg, scale_range);
    zero_scale.x = 0;
    zero_scale.y = 0;
    zero_scale.z = 0;
    burst->base.scale = zero_scale;
    burst->grow_frame = 0;
    vec3_set(&lifted_pos, burst->base.pos.x, burst->base.pos.y + TECH_BURST_Y_OFFSET, burst->base.pos.z);
    burst->base.pos = lifted_pos;
    burst->base.blend_mode = TECH_BURST_BLEND_ADD;
}
