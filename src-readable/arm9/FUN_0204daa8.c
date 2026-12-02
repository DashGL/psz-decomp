// FUN_0204daa8 - readable. matched: src/arm9/FUN_0204daa8.c
/* Return the BattlePartyActor pointer for party slot_idx via PartyMgr_GetMemberActor. */
#include <psz_combat.h>

BattlePartyActor *BattleParty_GetMember(s32 slot_idx)
{
    return PartyMgr_GetMemberActor(slot_idx);
}
