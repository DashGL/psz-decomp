// FUN_0203e4e4 - readable. matched: src/arm9/FUN_0203e4e4.c
/* Return whether a player actor's kill combo count is a nonzero multiple of ten. */
#include <psz_stage_v5.h>

s32 PlayerActor_IsKillMilestoneV5(PlayerActorV5 *actor)
{
    s32 kill_count = actor->kill_combo_count;
    s32 reached = 0;

    if (kill_count && !STAGE_V5_DIV_REM(kill_count, PLAYER_V5_KILL_COMBO_MOD))
        reached = 1;
    return reached;
}
