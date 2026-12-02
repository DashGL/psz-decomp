// FUN_02036f08 - readable. matched: src/arm9/FUN_02036f08.c
/* Set an effect lock bit on a stage actor, pausing the fx child on the first active lock. */
#include <psz_stage_v2.h>

void StageActor_LockFxBit(StageActorV2 *actor, u32 bit_shift)
{
    u32 bit_mask;
    if (!actor->fx_lock_mask) {
        StageActorFxChild *fx_node = actor->fx_child;
        if (fx_node)
            fx_node->flags |= STAGE_FX_CHILD_PAUSE_BIT;
    }
    bit_mask = 1u << bit_shift;
    actor->fx_lock_mask |= bit_mask;
}
