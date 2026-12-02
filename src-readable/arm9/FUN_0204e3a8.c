// FUN_0204e3a8 - readable. matched: src/arm9/FUN_0204e3a8.c
/* Look up an area technique's effective radius and apply its buff to all party slots in range. */
#include <psz_stage_v4.h>

void BattleParty_ApplyAreaTechBuff(s32 caster_id, s32 tech_id)
{
    BattleTechRangeRecV4 full_rec;
    BattleTechRangeSubV4 sub_rec;
    const BattleTechRangeRecV4 *src = TechParam_LookupRecordV4(BATTLE_TECH_PARAM_GROUP, tech_id);
    u32 range_fx;
    s32 slot_idx;
    full_rec = *src;
    sub_rec = full_rec.sub;
    range_fx = STAGE_V4_U8_TO_FX32(sub_rec.bytes[2]);
    if (PartyMgr_GetMemberActorV4(caster_id)) {
        for (slot_idx = 0; slot_idx <= BATTLE_PARTY_MAX_SLOT; slot_idx++)
            if (BattleParty_IsInRangeV4(caster_id, slot_idx, range_fx))
                BattleParty_ApplyRangeBuffV4(caster_id, slot_idx, tech_id);
    }
}
