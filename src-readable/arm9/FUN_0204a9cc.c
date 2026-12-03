// FUN_0204a9cc - readable. matched: src/arm9/FUN_0204a9cc.c
/* Iterate collision overlaps for an attack query, deduplicate targets, invoke combat hits, and spawn hit FX. */
#define FB_SELF_0204A9CC
#include "psz_arm9_final_b.h"

int Hitbox_DispatchOverlaps(u32 *query)
{
    FbHitFxDesc fx_desc;
    FbVec3S32 hit_pos;
    int damage, hit_count;
    u32 plane[2];
    u8 *node;
    u32 attacker_id, attack_kind;
    int chain_locked;
    u32 defend_token;
    int is_special, is_boost, did_hit;
    int hit_any = 0;

    if (g_FbHitGlobalState.ptr && query[1] != ~0u) {
        hit_count = 0;
        node = FbColSys_GetOverlapHead(FbColSys_Get(), query[1]);
        while (node) {
            u8 *entry = node + 8;

            if (entry && (FB_LP_U32(entry, 0x34) & 1)) {
                u32 target_id;
                int is_dup, slot_idx;

                target_id = FB_LP_U32(entry, 0x40);
                defend_token = FB_LP_U32(entry, 0x30);
                is_dup = 0;
                for (slot_idx = 0; slot_idx < 10; slot_idx++) {
                    if (g_FbHitGlobalState.ptr->prev_ids[slot_idx] == FB_LP_U32(entry, 0x38)) {
                        is_dup = 1;
                        break;
                    }
                }
                for (slot_idx = 0; slot_idx < 10; slot_idx++) {
                    if (g_FbHitGlobalState.ptr->cur_ids[slot_idx] == ~0u) {
                        g_FbHitGlobalState.ptr->cur_ids[slot_idx] = FB_LP_U32(entry, 0x38);
                        break;
                    }
                }

                if (!is_dup) {
                    attacker_id = query[0];
                    attack_kind = query[3];
                    if (!query[12] && attacker_id != target_id) {
                        u8 *actor;

                        if (query[8])
                            FB_CALL_HIT_CB(query[8], query[9], target_id, defend_token);
                        is_special = 0;
                        is_boost = 0;
                        actor = FbEntity_IsLocalPlayer(attacker_id);
                        if (actor) {
                            int eligible;

                            chain_locked = FbPlayer_IsChainLocked(actor);
                            eligible = FB_SELECT_BOOL(!chain_locked && FbCombat_CanChainTarget(attacker_id, target_id));
                            if (eligible && FB_S32_AT(actor, 0x240) == 12)
                                is_special = 1;
                            else
                                is_special = 0;
                            if (eligible && FbAttack_IsBoostEligible(attack_kind))
                                is_boost = 1;
                            else
                                is_boost = 0;
                            if (is_special)
                                FbPlayer_StartChain(actor, FbEntity_GetChainGroup(target_id), g_FbHitSpecialBoost);
                            else if (is_boost)
                                FbPlayer_StartChain(actor, FbEntity_GetChainGroup(target_id), g_FbHitGlobalState.boost_val);
                            else if (!chain_locked)
                                FbPlayer_FinishNetSync(actor);
                        }
                        Combat_ExecuteHit(attacker_id, attack_kind, target_id, defend_token, &damage);
                        if (damage > 0)
                            did_hit = 1;
                        else
                            did_hit = 0;
                        if (query[10])
                            FB_CALL_HIT_CB(query[10], query[11], target_id, defend_token);
                        if (actor && did_hit) {
                            if (attack_kind == 3 || attack_kind == 6)
                                FbCombat_RecordChainHit(attacker_id, target_id, 1, defend_token);
                            else if (is_special) {
                                FbPlayer_ConfirmChainHit(actor);
                                FbCombat_RecordChainHit(attacker_id, target_id, 2, defend_token);
                            } else if (is_boost) {
                                FbPlayer_ConfirmChainHit(actor);
                                FbCombat_RecordChainHit(attacker_id, target_id, 2, defend_token);
                            }
                        }
                    }
                    if (!FbEntity_IsValidAttacker(target_id)) {
                        FbFxDesc_Init(&fx_desc);
                        FbColShape_GetCenter(entry + 12, plane);
                        vec3_set(&hit_pos, plane[0], query[2], plane[1]);
                        fx_desc.pos = hit_pos;
                        fx_desc.effect_id = 36;
                        FbFxDesc_SetHitSfx(&fx_desc, query[5], query[6], -1);
                        FbEffect_Spawn(&fx_desc, 0, 0);
                    }
                    hit_any = 1;
                    hit_count++;
                }
            }
            if (FB_INT(query[7]) < 0 || hit_count < FB_INT(query[7]))
                node = FB_LP_PTR(node, 4);
            else
                node = 0;
        }
    }
    return hit_any;
}
