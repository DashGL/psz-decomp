// FUN_020ab750 - readable. matched: src/arm9/FUN_020ab750.c
/* Release every non-null active effect handle stored in the actor's 7 effect slots. */
#include <psz_ui_v2.h>

void ActorEffectSlots_ReleaseAll(ActorCombatStats *actor)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < ACTOR_EFFECT_SLOT_COUNT; slot_idx++) {
        void *effect = actor->effect_slots[slot_idx];

        if (effect)
            ActorEffect_Release(effect);
    }
}
