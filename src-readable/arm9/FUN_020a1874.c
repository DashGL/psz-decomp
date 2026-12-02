// FUN_020a1874 - readable. matched: src/arm9/FUN_020a1874.c
/* Activate a stage barrier on mode 0, playing barrier sound effects and waking child nodes. */
#include <psz_hud_sys.h>

void StageBarrierObj_SetState(StageBarrierObj *barrier, int mode)
{
    int node_idx;

    switch (mode) {
    case 0:
        if ((barrier->state_flags & STAGE_BARRIER_ACTIVE_BIT) == 0) {
            VecFx32 sfx_pos_a = barrier->position;
            StageSfx_PlayAtPos(STAGE_BARRIER_SFX_GROUP, 1, &sfx_pos_a);
            {
                VecFx32 sfx_pos_b = barrier->position;
                StageSfx_PlayAtPos(STAGE_BARRIER_SFX_GROUP, 0, &sfx_pos_b);
            }
        }
        barrier->state_flags |= STAGE_BARRIER_ACTIVE_BIT;
        if (barrier->has_nodes) {
            for (node_idx = 0; node_idx < barrier->node_count; node_idx++)
                StageBarrierNode_Activate(&barrier->nodes[node_idx]);
        }
        break;
    case 1:
        break;
    }
}
