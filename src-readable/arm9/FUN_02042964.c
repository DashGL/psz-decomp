// FUN_02042964 - readable. matched: src/arm9/FUN_02042964.c
/* Compute combat hit accuracy from attacker ATA, defender EVP, and distance modifier, then roll hit. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 CombatDmg_CalcHitChanceV5(CombatAttackerCppV5 *attacker, CombatDefenderCppV5 *defender, s32 dist_mod)
{
    if (attacker->guaranteed_hit == 1)
        return 1;
    if (STAGE_V5_BOOL_TEST(attacker->atk_type == 3))
        return 1;
    if (STAGE_V5_BOOL_TEST(attacker->atk_type == 2))
        return 1;

    {
        u32 atk_flags = attacker->flags;
        s32 base_acc;
        s32 evp_pen;
        s32 final_acc;

        if (STAGE_V5_BOOL_TEST(atk_flags & 1))
            return 1;
        base_acc = ((attacker->ata_c + (attacker->ata_a + attacker->ata_b)) * 4) / 10;
        evp_pen = STAGE_V5_FX_MUL(defender->evp_c + (defender->evp_a + defender->evp_b), 0x333);
        base_acc -= evp_pen;
        final_acc = STAGE_V5_FX_MUL(base_acc, attacker->acc_scale);
        if (attacker->atk_type == 1 && !STAGE_V5_BOOL_TEST(atk_flags & 4)) {
            s32 dist_scale = 100 - ((dist_mod * 2) >> FX32_SHIFT);
            if (dist_scale < 0)
                dist_scale = 0;
            final_acc = (final_acc * dist_scale) / 100;
        }
        return CombatDmg_RollAccuracyV5(final_acc);
    }
}

#ifdef __cplusplus
}
#endif
