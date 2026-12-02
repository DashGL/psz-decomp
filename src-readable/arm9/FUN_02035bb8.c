// FUN_02035bb8 - readable. matched: src/arm9/FUN_02035bb8.c
/* Populate a combat attack stat block from a stage actor's stats, status buffs, and attack record. */
#include <psz_stage_v5.h>

void StageActor_BuildAttackStatsV5(StageActorV5 *actor, StageAtkStatsOutV5 *out_stats, s32 atk_idx)
{
    StageAtkMetaTableV5 *meta_tbl = actor->atk_meta;
    StageAtkRecordV5 *atk_rec = StageActor_GetAtkRecordV5(actor, meta_tbl->entries[atk_idx].record_id);
    s16 *stat_arr = actor->stats;
    void *status_ptr;
    s32 elem_idx;

    if (out_stats->atk_kind != STAGE_ATK_KIND_TECH) {
        out_stats->phys_power = stat_arr[3];
        out_stats->phys_power = STAGE_V5_FX_MUL(out_stats->phys_power, StatusComp_GetStatMultV5(actor->status_comp, 1));
        out_stats->scaled_base = FixedMath_MulFx32V5(FX32_ONE, atk_rec->power_scale);
        out_stats->tech_power = stat_arr[7];
        out_stats->tech_power = STAGE_V5_FX_MUL(out_stats->tech_power, atk_rec->mag_scale);
        out_stats->tech_power = STAGE_V5_FX_MUL(out_stats->tech_power, StatusComp_GetStatMultV5(actor->status_comp, 1));
    }

    out_stats->accuracy = stat_arr[8];
    out_stats->level = stat_arr[0];
    status_ptr = actor->status_comp;
    out_stats->buff_a = StatusComp_GetBuffLevelV5(status_ptr);
    out_stats->buff_b = StatusComp_GetBuffLevelV5(status_ptr);
    out_stats->hit_kind = atk_rec->hit_kind;
    out_stats->elem_kind = atk_rec->elem_kind;

    for (elem_idx = 0; elem_idx < STAGE_ATK_ELEM_COUNT; elem_idx++)
        out_stats->elem_power[elem_idx] = STAGE_V5_FX_MUL(atk_rec->elem_rates[elem_idx], StatusComp_GetStatMultV5(actor->status_comp, 1));

    out_stats->status_kind = atk_rec->status_kind;
    out_stats->status_rate = atk_rec->status_rate;

    if (STAGE_V5_EQ3_BOOL(actor->actor_class)) {
        out_stats->status_override_a = STAGE_V5_HANDLE_NONE;
        out_stats->status_override_b = STAGE_V5_HANDLE_NONE;
    }

    out_stats->actor_class_bonus = StageActor_GetClassBonusV5(actor);
}
