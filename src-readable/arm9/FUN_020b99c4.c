// FUN_020b99c4 - readable. matched: src/arm9/FUN_020b99c4.c
/* Finalize a battle animation task and clear its underlying animation active flag. */
#include <psz_engine_v4.h>

void BattleAnimTask_Finalize(BattleAnimTask *task)
{
    if (task->kind == BATTLE_ANIM_KIND_SPECIAL) {
        if (task->remaining_frames > 0) {
            BattleAnimOwner *parent = task->owner;

            BattleAnimState_FinishSpecial(parent->anim, parent->anim_arg, 0);
        }
    } else if (task->remaining_frames > 0)
        BattleAnimState_FinishNormal(task->owner->anim);
    task->owner->anim->active_flag = 0;
}
