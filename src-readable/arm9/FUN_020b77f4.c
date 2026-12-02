// FUN_020b77f4 - readable. matched: src/arm9/FUN_020b77f4.c
/* Reflect a battle target position across the owner's center point and arm the 60-frame timer. */
#include <psz_engine_v5.h>

void BattleTarget_ReflectAcrossCenter(BattleReflectTask *task)
{
    VecFx32 target_pos;
    VecFx32 reflected_pos;
    VecFx32 doubled_center;

    if (BattleTarget_QueryPos(task, &target_pos)) {
        VecFx32 *center = &task->owner->center;

        vec3_set(&doubled_center,
                 ENG5_FX_MUL(center->x, BATTLE_REFLECT_SCALE),
                 ENG5_FX_MUL(center->y, BATTLE_REFLECT_SCALE),
                 ENG5_FX_MUL(center->z, BATTLE_REFLECT_SCALE));
        vec3_set(&reflected_pos,
                 doubled_center.x - target_pos.x,
                 doubled_center.y - target_pos.y,
                 doubled_center.z - target_pos.z);
        target_pos = reflected_pos;
        BattleMover_SetTargetPos(task->owner->mover, &target_pos);
        task->timer = BATTLE_REFLECT_TIMER_FRAMES;
    } else
        task->timer = 0;
}
