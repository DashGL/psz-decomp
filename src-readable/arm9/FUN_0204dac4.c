// FUN_0204dac4 - readable. matched: src/arm9/FUN_0204dac4.c
/* Return 1 when the party member at slot_idx is in state 3 (ready). */
#include <psz_combat.h>

s32 BattleParty_IsMemberReady(s32 slot_idx)
{
    if (PartyMgr_GetMemberState(slot_idx) == BATTLE_PARTY_STATE_READY)
        return 1;
    return 0;
}
