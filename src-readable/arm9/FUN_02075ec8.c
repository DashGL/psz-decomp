// FUN_02075ec8 - readable. matched: src/arm9/FUN_02075ec8.c
/* Return 1 when the remote player actor's player ID maps to an active party slot. */
#include <psz_action_ui.h>

int RemotePlayerActor_IsInParty(PlayerActionActor *actor)
{
    if (PartyMgr_GetSlotByPlayerId(actor->player_id))
        return 1;
    return 0;
}
