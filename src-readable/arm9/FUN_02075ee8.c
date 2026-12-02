// FUN_02075ee8 - readable. matched: src/arm9/FUN_02075ee8.c
/* Set the synchronized stat halfword on a remote player actor. */
#include <psz_action_ui.h>

void RemotePlayerActor_SetSyncedStat(PlayerActionActor *actor, u32 stat_val)
{
    actor->synced_stat = stat_val;
}
