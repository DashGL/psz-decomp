// FUN_0204e50c - readable. matched: src/arm9/FUN_0204e50c.c
/* Apply an area-of-effect technique pulse across all four party slots within the table-5 radius of the caster. */
#define G9_USE_ARM_CRT_CLEAR
#include "psz_game_v9.h"

void Tech_ApplyPartyAreaPulse(s32 source_id, s32 tech_id)
{
    G9TechParamRec tech_rec;
    G9TechAreaData area_data;
    u32 stats_snap[2];
    s32 has_buff = 0;
    u32 pulse_radius;
    s32 party_idx;
    tech_rec = G9_AS_TECH_PARAM_REC(G9ParamTable_GetEntry(G9_TECH_TABLE_ID, tech_id));
    area_data = G9_TECH_AREA_DATA(tech_rec);
    pulse_radius = G9_AS_U32(area_data.raw[2]) << FX32_SHIFT;
    if (G9Actor_FindById(G9_AS_U32(source_id))) {
        for (party_idx = 0; party_idx <= G9_PARTY_MAX_IDX; party_idx++) {
            if (G9Party_IsMemberInRange(source_id, party_idx, pulse_radius)) {
                void *member;
                has_buff = 0;
                crt_clear(G9_AS_U8_PTR(stats_snap), 8);
                if (G9_ENUM_BOOL(G9Actor_GetKind(G9_AS_U32(party_idx)) == G9_ACTOR_KIND_PLAYER)) {
                    member = g_G9LocalPlayer;
                    if (member) {
                        G9ActorStats_Snapshot(stats_snap, G9_ACTOR_STATS_PTR(member));
                        if (G9Actor_HasActiveBuff(member))
                            has_buff = 1;
                    }
                } else {
                    member = G9Actor_FindById(G9_AS_U32(party_idx));
                    if (member) {
                        G9ActorStats_Snapshot(stats_snap, G9_ACTOR_STATS_PTR(member));
                        if (G9Actor_HasActiveBuff(member))
                            has_buff = 1;
                    }
                }
                if (has_buff)
                    G9Tech_ApplyBuffedPulse(source_id, party_idx, tech_id, G9_TECH_PULSE_BUFF_FX);
                else
                    G9Tech_ApplyBasePulse(source_id, party_idx, tech_id);
            }
        }
    }
}
