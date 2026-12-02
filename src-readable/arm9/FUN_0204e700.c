// FUN_0204e700 - readable. matched: src/arm9/FUN_0204e700.c
/* Extend a status timer on all party members within range of the source member. */
#include <psz_stage_v3.h>

void BattleParty_ApplyAreaStatus(s32 source_id, u32 duration, u32 range)
{
    s32 slot_idx;
    if (!range)
        range = BATTLE_AREA_DEF_RANGE;
    if (PartyMgr_GetMemberActorV3(source_id))
        for (slot_idx = 0; slot_idx <= BATTLE_PARTY_MAX_SLOT; slot_idx++)
            if (BattleParty_IsInRangeV3(source_id, slot_idx, range))
                BattlePkt_SendStatusTimerV3(slot_idx, duration);
}
