// FUN_0207eff8 - readable. matched: src/arm9/FUN_0207eff8.c
/* Update a kind-34 expanding effect by adding its expansion step to all three scale axes. */
#include <psz_menu_sys.h>

int TechFxExpand_Update(TechFxExpand *effect)
{
    int finished = TechEffectBase_Update(effect);
    if (!finished && TechEffectBase_IsActive(effect)) {
        VecFx32 cur_scale = effect->base.scale;
        VecFx32 next_scale;
        fx32 grow_step = effect->scale_step;
        vec3_set(&next_scale, grow_step + cur_scale.x, grow_step + cur_scale.y, grow_step + cur_scale.z);
        effect->base.scale = next_scale;
    }
    return finished;
}
