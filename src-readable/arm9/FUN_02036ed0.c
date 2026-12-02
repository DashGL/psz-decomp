// FUN_02036ed0 - readable. matched: src/arm9/FUN_02036ed0.c
/* Clear an effect lock bit on a stage actor, unpausing the fx child when no locks remain. */
#include <psz_stage_v2.h>

void StageActor_UnlockFxBit(StageActorV2 *actor, u32 bit_shift)
{
    u32 bit_mask = 1u << bit_shift;
    if (actor->fx_lock_mask == bit_mask) {
        StageActorFxChild *fx_node = actor->fx_child;
        if (fx_node)
            fx_node->flags &= ~STAGE_FX_CHILD_PAUSE_BIT;
    }
    actor->fx_lock_mask &= ~bit_mask;
}
