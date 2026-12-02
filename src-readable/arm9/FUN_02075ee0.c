// FUN_02075ee0 - readable. matched: src/arm9/FUN_02075ee0.c
/* Set the maximum HP halfword on a remote player actor. */
#include <psz_action_ui.h>

void RemotePlayerActor_SetMaxHp(PlayerActionActor *actor, u32 max_hp)
{
    actor->max_hp = max_hp;
}
