// FUN_0203bcc4 - readable. matched: src/arm9/FUN_0203bcc4.c
/* Check whether a guarding shield-bearing player blocks an incoming directional attack and consume guard PP. */
#include "psz_arm9_final_b.h"

#ifdef __cplusplus
extern "C" {
#endif

int PlayerObj_TryGuardHit(void *player, s16 *damage_cost, int *attacker_id)
{
    FbGuardEquipValue equip_val;
    int delta_xz[2];
    FbWeaponKey4 key_a, key_b;
    u32 dist_sq, inv_len;
    int has_shield, is_active, attacker_ok, pp_cost, has_pp;
    FbGuardTarget *attacker;
    int cos_threshold, trig_idx, sin_val, cos_val, dot_val;

    FB_GUARD_SUB(player)->GetEquippedWeapon(&equip_val);
    has_shield = 0;
    key_a = FB_GUARD_KEY_FROM(equip_val);
    if (FbWeaponKey_HasSubType(&key_a, 0)) {
        key_b = FB_GUARD_KEY_FROM(equip_val);
        if (FbWeaponKey_IsCategory(&key_b, 6))
            has_shield = 1;
    }
    is_active = (FB_GUARD_SELF(player)->IsGuarding() && !FbPlayer_IsAnimPlaying(player));

    if (has_shield && is_active) {
        attacker_ok = FbEntity_IsValidAttacker(*attacker_id);
        pp_cost = FbMath_AbsInt(*damage_cost) / 10;
        if (pp_cost <= 0)
            pp_cost = 1;
        has_pp = (FB_GUARD_CUR_PP(player) >= pp_cost);
        if (attacker_ok && has_pp) {
            attacker = FbEntity_GetActorBody(FbEntityRegistry_Find(g_FbEntityRegistryData, *attacker_id));
            if (attacker) {
                FbGuardTargetPos *target_pos = &attacker->pos;

                if (target_pos) {
                    cos_threshold = g_FbGuardCosTable[1];
                    trig_idx = (FB_INT(FB_GUARD_YAW(player)) >> 4) * 2;
                    {
                        int dx = target_pos->x - FB_GUARD_POS_X(player);
                        int dz = target_pos->z - FB_GUARD_POS_Z(player);

                        delta_xz[0] = dx;
                        delta_xz[1] = dz;
                    }
                    sin_val = g_FbSinCosTableData[trig_idx];
                    cos_val = g_FbSinCosTableData[trig_idx + 1];
                    FbVec2_LengthSq(delta_xz);
                    if (delta_xz[0] || delta_xz[1]) {
                        dist_sq = FbVec2_LengthSq(delta_xz);
                        FbMath_InvSqrtFx(&inv_len, &dist_sq);
                        delta_xz[0] = FB_FX_MUL_ROUND_LL(delta_xz[0], FB_INT(inv_len));
                        delta_xz[1] = FB_FX_MUL_ROUND_LL(delta_xz[1], FB_INT(inv_len));
                    }
                    dot_val = FB_FX_MUL_ROUND_LL(delta_xz[0], sin_val) + FB_FX_MUL_ROUND_LL(delta_xz[1], cos_val);
                    if (dot_val > cos_threshold) {
                        if (FbPlayer_CanConsumePp(player))
                            FbPlayer_ConsumePp(player, FB_S16(-pp_cost));
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
