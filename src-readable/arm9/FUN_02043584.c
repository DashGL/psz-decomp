// FUN_02043584 - readable. matched: src/arm9/FUN_02043584.c
/* Compute final HP/PP damage values and combat hit flags from damage input parameters and scales. */
#include <psz_stage_v5.h>

void CombatDmg_BuildOutputV5(void *attacker_ctx, void *defender_ctx, CombatDmgInputV5 *dmg_in, CombatDmgResultV5 *dmg_out, s32 *hit_status, CombatDmgScaleV5 *scale_cfg)
{
    u32 mode_flags;
    s32 is_fixed;

    *hit_status = 1;
    mode_flags = dmg_in->mode_flags;
    is_fixed = STAGE_V5_BOOL_TEST(mode_flags & DMG_CALC_FLAG_FIXED);
    if (is_fixed) {
        dmg_out->dmg_hp = dmg_in->fixed_a;
        dmg_out->dmg_pp = dmg_in->fixed_b;
    } else {
        s32 is_scaled = STAGE_V5_BOOL_TEST(mode_flags & DMG_CALC_FLAG_SCALED);
        if (is_scaled) {
            dmg_out->dmg_hp = (scale_cfg->hp_scale * dmg_in->fixed_a) / 100;
            dmg_out->dmg_pp = (scale_cfg->pp_scale * dmg_in->fixed_b) / 100;
        } else {
            s32 base_sum = dmg_in->base_a + dmg_in->base_b + dmg_in->base_c;
            s32 mid_val = STAGE_V5_FX_MUL(base_sum, dmg_in->mult_a);
            dmg_out->dmg_hp = STAGE_V5_FX_MUL(mid_val, dmg_in->mult_b);
        }
    }
    if (STAGE_V5_BOOL_TEST(dmg_in->opt_flags & DMG_CALC_OPT_BIT1))
        dmg_out->result_flags |= DMG_OUT_FLAG_GUARD;
    if (STAGE_V5_BOOL_TEST(dmg_in->opt_flags & DMG_CALC_OPT_BIT0))
        dmg_out->result_flags |= DMG_OUT_FLAG_CRIT;
    dmg_out->extra_byte = 0;
}
