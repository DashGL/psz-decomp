// FUN_020b789c - readable. matched: src/arm9/FUN_020b789c.c
/* Advance a battle animation task by one frame and stop its owner when finished. */
#include <psz_engine_v4.h>

void BattleAnimTask_TickFrame(BattleAnimTask *task)
{
    BattleAnimOwner *parent = task->owner;

    BattleAnimState_Step(parent->anim);
    --task->remaining_frames;
    parent = task->owner;
    if (!parent->anim->active_flag || task->remaining_frames <= 0)
        parent->running = 0;
}
