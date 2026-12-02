// FUN_0203e09c - readable. matched: src/arm9/FUN_0203e09c.c
/* Add Photon Blast gauge gain from an outgoing hit or combo, clamping and notifying when full. */
#include <psz_stage_v5.h>

void PlayerActor_AddPBFromAttackV5(PlayerActorV5 *actor, u32 dmg_amount, s32 max_hp_div, s32 is_combo)
{
    s32 scaled_ratio;
    s32 party_idx;
    s32 tier_idx;

    if (!PlayerActor_IsAliveV5(actor) || PlayerActor_IsInLobbyV5(actor))
        return;

    scaled_ratio = PLAYER_V5_SCALE_DIV_C(dmg_amount, max_hp_div);
    party_idx = STAGE_V5_SUB_S32(PartyMgr_GetMemberCountV5(), 1);
    if (party_idx < 0 || party_idx >= PLAYER_V5_PB_LEVEL_MAX)
        party_idx = 0;

    if (is_combo == 1) {
        for (tier_idx = 0; tier_idx < PLAYER_V5_PB_COMBO_TIERS; tier_idx++) {
            if (actor->pb_combo_thresh[tier_idx] > scaled_ratio
                || tier_idx == PLAYER_V5_PB_COMBO_TIERS - 1) {
                s32 pb_gain = PLAYER_V5_MUL_DIV_100_C(actor->pb_combo_gain[tier_idx], actor->pb_level_mult[party_idx]);
                PLAYER_V5_ADD_S16(actor->vitals.pb_gauge, pb_gain);
                break;
            }
        }
    } else {
        s32 hit_tier;
        for (hit_tier = 0; hit_tier < PLAYER_V5_PB_HIT_TIERS; hit_tier++) {
            if (actor->pb_hit_thresh[hit_tier] > scaled_ratio
                || hit_tier == PLAYER_V5_PB_HIT_TIERS - 1) {
                s32 pb_gain = PLAYER_V5_MUL_DIV_100_C(actor->pb_hit_gain[hit_tier], actor->pb_level_mult[party_idx]);
                PLAYER_V5_ADD_S16(actor->vitals.pb_gauge, pb_gain);
                break;
            }
        }
    }

    if (actor->vitals.pb_gauge >= PLAYER_V5_PB_MAX) {
        actor->vitals.pb_gauge = PLAYER_V5_PB_MAX;
        PlayerHud_NotifyPBFullV5(actor->pb_notify_ctx, actor->net_actor_id, 0, 0, PLAYER_V5_PB_NOTIFY_ID);
    }
}
