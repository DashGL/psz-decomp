// FUN_0203bf3c - readable. matched: src/arm9/FUN_0203bf3c.c
/* Query the party slot index corresponding to this PlayerActor's player_id. */
#include <psz_player.h>

int PlayerActor_QueryPartySlot(const PlayerActor *actor)
{
    return PartyMgr_GetSlotByPlayerId(actor->player_id);
}
