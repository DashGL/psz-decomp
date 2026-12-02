// FUN_020abe5c - readable. matched: src/arm9/FUN_020abe5c.c
/* Raise the actor motion threshold when incoming value is positive and exceeds the current one. */
#include <psz_ui_v2.h>

s32 ActorMotion_TryRaiseThreshold(ActorCombatStats *actor, s32 new_threshold,
                                  s32 param_a, s32 param_b)
{
    s32 raised = 0;

    if (new_threshold > 0 && new_threshold > actor->motion_threshold) {
        ActorMotion_ApplyThreshold(actor, new_threshold, param_a, param_b);
        actor->motion_threshold = new_threshold;
        raised = 1;
    }
    return raised;
}
