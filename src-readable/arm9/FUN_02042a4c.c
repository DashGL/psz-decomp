// FUN_02042a4c - readable. matched: src/arm9/FUN_02042a4c.c
/* Resolve a combat hit: instant-kill, physical/technique damage, criticals, drain/recoil, status, and buffs. */
#define FB_SELF_02042A4C
#include "psz_arm9_final_b.h"

void Combat_ResolveAttackDamage(FbDmgResult *attack_out, int *attack_changed, FbDmgAttack *attack, FbDmgResult *defend_out, int *defend_changed, FbDmgDefense *defense, int distance)
{
    int ik_forced;
    int crit_range, crit_chance, combo_mult, power_mult, base_atp;
    int drain_base, drain_forced, drain_chance, drain_level;
    int buff_ok, buff_forced, buff_chance;
    int status_extra, status_forced, status_level, status_chance;
    int base_power, atk_kind, is_tech, damage;

    {
        int ik_enabled = 0, ik_chance = 0;

        ik_forced = 0;
        if (!attack->ik_disabled) {
            ik_enabled = 1;
            ik_chance = attack->ik_chance;
            ik_forced = attack->ik_forced;
        } else if (attack->weapon_element == 8) {
            ik_enabled = 1;
            ik_chance = attack->weapon_elem_chance;
        }
        if (fb_try_ik_tail(ik_enabled, ik_chance, ik_forced, defend_out, defend_changed, defense))
            return;
    }

    damage = 0;
    atk_kind = attack->kind;
    is_tech = fb_is_eq(atk_kind, 3);
    do {
        if (is_tech) {
            int rand_a, rand_b, scale_2x, mul_out, add_out, pow_out, base_fx, factor;
            int tech_tier, flat_fx, tier_idx, rand_mode;

            tech_tier = attack->tech_tier;
            rand_mode = attack->tech_rand_mode;
            factor = 4096;
            if (rand_mode == 1) {
                FbRng_RangeFx(&rand_a, g_FbTechRandMinA, g_FbTechRandMaxA);
                FbFx_MulAssign(&factor, &rand_a);
            } else if (rand_mode == 2) {
                FbRng_RangeFx(&rand_b, g_FbTechRandMinB, g_FbTechRandMaxB);
                FbFx_MulAssign(&factor, &rand_b);
            }
            tier_idx = FB_USUB(tech_tier, 1);
            if (tier_idx >= 0 && tier_idx < 4)
                FbFx_MulAssign(&factor, g_FbTechLevelScale + tier_idx);
            FB_FIX_FROM_INT(base_fx, attack->tech_base_power);
            FB_FIX_FROM_INT(flat_fx, attack->tech_flat_bonus);
            scale_2x = 8192;
            FbFx_MulOut(&mul_out, &base_fx, &scale_2x);
            add_out = FB_UADD(mul_out, flat_fx);
            FbFx_MulOut(&pow_out, &add_out, &factor);
            damage = FbFx_ToInt(&pow_out);
        } else if (fb_has_mask(attack->special_flags, 8))
            defend_out->flags |= 32;
        else if (fb_has_mask(attack->special_flags, 2))
            damage = FB_FX_MUL_ROUND(defense->max_hp, attack->fixed_ratio);
        else {
            int factor, attr_idx, val, def_val, resist_fx;

            base_power = attack->base_power;
            if (base_power <= 0)
                break;
            factor = 4096;
            attr_idx = defense->race_attr_idx;
            if (attr_idx != -1) {
                FB_FIX_FROM_INT(val, FB_UADD(attack->attr[attr_idx], 100));
                factor = FB_FX_MUL_ROUND(4096, val / 100);
            }
            if (attack->weapon_element == 9)
                factor = FB_FX_MUL_ROUND(factor, g_FbSpecialBonusScale[FB_USUB(attack->weapon_elem_level, 1)]);
            base_atp = FB_UADD(FB_UADD(base_power, attack->bonus_power), FB_FX_MUL_ROUND(attack->weapon_atp, factor));
            power_mult = attack->power_mult;
            combo_mult = attack->combo_mult;
            def_val = fb_has_mask(attack->attack_flags, 2) ? 0 : FB_UADD(defense->bonus_dfp, FB_UADD(defense->base_dfp, defense->armor_dfp));
            factor = 4096;
            if (fb_is_phys(is_tech, atk_kind)) {
                val = 0;
                switch (atk_kind) {
                case 0: val = defense->melee_resist; break;
                case 1: val = defense->ranged_resist; break;
                }
                FB_FIX_FROM_INT(resist_fx, FB_USUB(100, val));
                factor = FB_FX_MUL_ROUND(4096, resist_fx / 100);
            } else {
                if (attack->elem != -1) {
                    FB_FIX_FROM_INT(resist_fx, FB_USUB(100, defense->elem_resist[attack->elem]));
                    factor = FB_FX_MUL_ROUND(4096, resist_fx / 100);
                }
                if (fb_has_bit(defense->tech_guard_mask, 0))
                    factor = FB_FX_MUL_ROUND(factor, 3277);
            }
            damage = FB_USUB(FB_FX_MUL_ROUND(base_atp, power_mult), def_val) / 5;
            damage = FB_FX_MUL_ROUND(damage, combo_mult);
            damage = FB_FX_MUL_ROUND(damage, factor);
            if (damage < 0)
                damage = 0;
            crit_chance = FB_UADD(attack->crit_bonus, FB_UADD(attack->crit_base, attack->crit_weapon)) / 10;
            if (atk_kind == 1) {
                crit_range = attack->optimal_range;
                if (FB_FX_MUL_ROUND(crit_range, 3277) <= distance && distance <= crit_range)
                    crit_chance = FB_UADD(crit_chance, 5);
            }
            if (FbRng_RollPercent(crit_chance))
                defend_out->flags |= 8;
            if (fb_has_hmask(defend_out->flags, 8))
                damage = FB_UADD(damage, damage / 2);
            damage = FB_FX_MUL_ROUND(damage, FbDefense_GetBuffScale(defense->buff_arg_a, defense->buff_arg_b));
            if (attack->weapon_element == 13) {
                damage = FB_FX_MUL_ROUND(damage, g_FbLifeCostScale[FB_USUB(attack->weapon_elem_level, 1)]);
                *attack_changed = 1;
                attack_out->sp_delta = FB_UNEG(FbSpecial_GetPpCost(attack->weapon_elem_level));
                attack_out->hit_sub = 0;
            } else if (attack->weapon_element == 12 || attack->weapon_element == 16) {
                int bonus_ok = 1;

                if (attack->weapon_element == 16) {
                    if (FbRng_RollPercent(attack->weapon_elem_chance)) {
                        attack_out->flags |= 2048;
                        bonus_ok = 1;
                    } else
                        bonus_ok = 0;
                }
                if (bonus_ok)
                    damage = FB_FX_MUL_ROUND(damage, 6144);
                if (attack->weapon_element == 12) {
                    *attack_changed = 1;
                    val = FbSpecial_GetHpRecoilRatio(attack->weapon_elem_level);
                    attack_out->hp_delta = FB_UNEG(FB_FX_MUL_ROUND(attack->attacker_max_hp, val));
                    if (attack_out->hp_delta >= 0)
                        attack_out->hp_delta = -1;
                    attack_out->hit_sub = 0;
                    attack_out->flags |= 1024;
                }
            }
            damage = FB_FX_MUL_ROUND(damage, defense->dmg_scale);
        }
        *defend_changed = 1;
        defend_out->hp_delta = FB_UNEG(damage);
        defend_out->hit_type = attack->hit_type;
        defend_out->hit_tag = attack->hit_tag;
        if (fb_has_mask(attack->special_flags, 4))
            defend_out->flags |= 16;
        defend_out->hit_fx_kind = fb_has_hmask(defend_out->flags, 8) ? 1 : attack->hit_fx_kind;
        defend_out->flags |= 512;
        defend_out->flags |= 1024;
        defend_out->hit_sub = attack->hit_sub;
        defend_out->subtype = fb_calc_subtype(attack);
    } while (0);

    do {
        int drain_kind = -1;

        drain_level = 0;
        drain_chance = 0;
        drain_forced = 0;
        if (fb_has_hmask(attack_out->flags, 2048)) {
            drain_kind = 4;
            drain_level = attack->weapon_elem_level;
            drain_forced = 1;
        } else if (attack->drain_id != -1) {
            drain_kind = attack->drain_id;
            drain_level = attack->drain_level;
            drain_chance = attack->drain_chance;
            drain_forced = attack->drain_forced;
        } else {
            switch (attack->weapon_element) {
            case 6: drain_kind = 0; break;
            case 7: drain_kind = 1; break;
            case 10: drain_kind = 2; break;
            case 11: drain_kind = 3; break;
            }
            if (drain_kind != -1) {
                drain_level = attack->weapon_elem_level;
                drain_chance = attack->weapon_elem_chance;
            }
        }
        drain_base = defend_out->hp_delta;
        if (drain_kind != -1 && !fb_has_bit(defense->drain_immune_mask, drain_kind)) {
            int ratio, roll_chance;

            FB_CALC_RESIST(ratio, defense);
            roll_chance = FB_FX_MUL_ROUND(drain_chance, ratio);
            if (drain_forced || FbRng_RollPercent(roll_chance)) {
                int lv_idx = FB_USUB(drain_level, 1);
                int amount;

                if (lv_idx < 0)
                    lv_idx = 0;
                else if (lv_idx >= 5)
                    lv_idx = 4;
                amount = g_FbDrainTable[drain_kind][lv_idx];
                if (drain_kind != 2) {
                    amount = FB_FX_MUL_ROUND(drain_base, amount);
                    amount = FbMath_AbsIntAlt(amount);
                }
                switch (drain_kind) {
                case 0: attack_out->hp_delta = amount; break;
                case 1: attack_out->pp_delta = amount; break;
                case 2: attack_out->sp_delta = amount; break;
                case 3: attack_out->pb_delta = amount; break;
                case 4:
                    attack_out->hp_delta = FB_UNEG(amount);
                    attack_out->hit_sub = 0;
                    attack_out->flags |= 1024;
                    break;
                default: continue;
                }
                *attack_changed = 1;
            }
        }
    } while (0);

    {
        int status_kind = -1;

        status_level = 0;
        status_chance = 0;
        status_forced = 0;
        status_extra = 0;
        if (attack->status_id != -1) {
            status_kind = attack->status_id;
            status_level = attack->status_level;
            status_chance = attack->status_chance;
            status_forced = attack->status_forced;
            status_extra = attack->status_extra;
        } else {
            switch (attack->weapon_element) {
            case 1: status_kind = 0; break;
            case 2: status_kind = 1; break;
            case 3: status_kind = 2; break;
            case 4: status_kind = 3; break;
            case 5: status_kind = 4; break;
            case 14: status_kind = 5; break;
            }
            if (status_kind != -1) {
                status_level = attack->weapon_elem_level;
                status_chance = attack->weapon_elem_chance;
            }
        }
        if (status_kind != -1 && !fb_has_bit(defense->status_immune_mask, status_kind)) {
            int ratio, roll_chance;

            FB_CALC_RESIST(ratio, defense);
            roll_chance = FB_FX_MUL_ROUND(status_chance, ratio);
            if (status_forced || FbRng_RollPercent(roll_chance)) {
                *defend_changed = 1;
                defend_out->status_id = status_kind;
                defend_out->status_level = status_level;
                defend_out->status_extra = status_extra;
            }
        }
    }

    {
        int buff_idx = 0;

        do {
            int amount = 0;

            buff_chance = 0;
            buff_forced = 0;
            if (attack->buff[buff_idx].amount) {
                amount = attack->buff[buff_idx].amount;
                buff_chance = attack->buff[buff_idx].chance;
                buff_forced = attack->buff[buff_idx].forced;
            } else {
                int elem = attack->weapon_element;

                if ((!buff_idx && elem == 17) || (buff_idx == 1 && elem == 18)) {
                    int abs_lv = FbMath_AbsInt(attack->weapon_elem_level);

                    amount = FB_UNEG(abs_lv);
                    buff_chance = attack->weapon_elem_chance;
                }
            }
            if (amount) {
                buff_ok = 0;
                if (amount < 0) {
                    if (!fb_has_bit(defense->debuff_immune_mask, buff_idx)) {
                        int ratio, roll_chance;

                        FB_CALC_RESIST(ratio, defense);
                        roll_chance = FB_FX_MUL_ROUND(buff_chance, ratio);
                        if (buff_forced || FbRng_RollPercent(roll_chance))
                            buff_ok = 1;
                    }
                } else if (amount > 0)
                    buff_ok = 1;
                if (buff_ok) {
                    *defend_changed = 1;
                    defend_out->buff_deltas[buff_idx] = amount;
                }
            }
            buff_idx++;
        } while (buff_idx < 2);
    }
}
