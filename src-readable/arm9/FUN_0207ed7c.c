// FUN_0207ed7c - readable. matched: src/arm9/FUN_0207ed7c.c
/* Update a rising vertical sub-effect by adding its rise speed to the Y position. */
#include <psz_menu_sys.h>

int TechFxRise_Update(TechFxRise *effect)
{
    int finished = TechEffectBase_Update(effect);
    if (!finished && TechEffectBase_IsActive(effect)) {
        VecFx32 next_pos;
        vec3_set(&next_pos, effect->base.pos.x, effect->rise_speed + effect->base.pos.y, effect->base.pos.z);
        effect->base.pos = next_pos;
    }
    return finished;
}
