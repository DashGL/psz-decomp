// FUN_0203e18c - readable. matched: src/arm9/FUN_0203e18c.c
/* Add Photon Blast gauge gain from incoming damage scaled by party size and clamped to maximum. */
#include <psz_stage_v5.h>

void PlayerActor_AddPBFromDamageV5(PlayerActorV5 *actor, u32 dmg_amount, s32 max_hp_div)
{
    s32 dmg_ratio = PLAYER_V5_NEG_SCALE_DIV(dmg_amount, PLAYER_V5_PB_SCALE, max_hp_div);
    s32 party_idx = PartyMgr_GetMemberCountV5() - 1;

    if (PlayerActor_IsAliveV5(actor) && !PlayerActor_IsInLobbyV5(actor)) {
        s32 tier_idx;
        if (party_idx < 0 || party_idx >= PLAYER_V5_PB_LEVEL_MAX)
            party_idx = 0;
        if (dmg_ratio >= 0 && dmg_ratio <= PLAYER_V5_PB_SCALE_MAX) {
            for (tier_idx = 0; tier_idx < PLAYER_V5_PB_HIT_TIERS; tier_idx++) {
                if (actor->pb_dmg_thresh[tier_idx] > dmg_ratio
                    || tier_idx == PLAYER_V5_PB_HIT_TIERS - 1) {
                    u32 base_gain = actor->pb_dmg_gain[tier_idx];
                    u32 party_mult = actor->pb_level_mult[party_idx];
                    s32 pb_gain = PLAYER_V5_MUL_DIV_100(base_gain, party_mult);
                    PLAYER_V5_ADD_S16(actor->vitals.pb_gauge, pb_gain);
                    break;
                }
            }
            if (actor->vitals.pb_gauge > PLAYER_V5_PB_MAX)
                actor->vitals.pb_gauge = PLAYER_V5_PB_MAX;
        }
    }
}
