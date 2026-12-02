// FUN_0203c15c - readable. matched: src/arm9/FUN_0203c15c.c
/* Store action parameters (+0x20c/+0x210) on a PlayerActor and zero +0x214. */
#include <psz_player.h>

void PlayerActor_SetActionParams(PlayerActor *actor, s32 param_a, s32 param_b)
{
    actor->action_param_b = param_b;
    actor->action_param_a = param_a;
    actor->action_param_c = 0;
}
