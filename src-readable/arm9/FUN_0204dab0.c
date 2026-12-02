// FUN_0204dab0 - readable. matched: src/arm9/FUN_0204dab0.c
/* Return 1 when the party member at slot_idx is in state 1 (active). */
#include <psz_combat.h>

s32 BattleParty_IsMemberActive(s32 slot_idx)
{
    if (PartyMgr_GetMemberState(slot_idx) == BATTLE_PARTY_STATE_ACTIVE)
        return 1;
    return 0;
}
