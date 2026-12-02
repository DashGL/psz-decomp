// FUN_0204ff78 - readable. matched: src/arm9/FUN_0204ff78.c
/* Roll resistance and probability checks to optionally inflict a status ailment on a target actor. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void BattleStatus_TryInflictAilmentV5(BattleAilmentStateCppV5 *state, s32 target_id, u32 resist_idx)
{
    s32 resist_stats[29];
    s32 should_inflict;
    void *reg_entry;

    FX_V5_NULL_GUARD_2(state);
    should_inflict = 0;
    reg_entry = StageActorRegistry_FindV5(g_StageActorRegistryV5, target_id);
    if (reg_entry) {
        BattleAilmentEntityCppV5 *entity = FX_V5_AS_AILMENT_ENTITY(reg_entry);
        if (entity) {
            s32 *threshold_ptr;
            s32 ailment_bit;
            resist_stats[0] = STAGE_V5_HANDLE_NONE;
            entity->GetResistBlock(resist_stats, resist_idx);
            ailment_bit = state->ailment_id;
            ailment_bit = FX_V5_VOL_S32(ailment_bit);
            if (!FX_V5_IS_AILMENT_RESISTED(resist_stats[12], ailment_bit))
                should_inflict = 1;
            else
                should_inflict = 0;
            threshold_ptr = &entity->resist_threshold;
            if (threshold_ptr) {
                if (state->power_score <= *threshold_ptr)
                    should_inflict = 0;
                else if (StageRng_NextRangeV5(100) > state->inflict_chance)
                    should_inflict = 0;
            }
        }
    }
    if (should_inflict)
        BattleStatus_InflictAilmentV5(target_id, state->ailment_id, state->ailment_arg_a, state->ailment_arg_b);
    state->power_score = 0;
}

#ifdef __cplusplus
}
#endif
