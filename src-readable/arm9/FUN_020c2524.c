// FUN_020c2524 - readable. matched: src/arm9/FUN_020c2524.c
/* Advance an active 2D animation task by one tick and mark finished when complete. */
#include <psz_engine_v4.h>

void G2dAnimTask_StepFrame(G2dAnimTask *task)
{
    if (task->playing) {
        G2dAnimChild *anim_obj = task->child;

        if (NNS_G2dTickAnimController(anim_obj->anim_ctx, anim_obj->frame_state))
            task->finished = 1;
    }
}
