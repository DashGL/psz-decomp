// FUN_020999ec - readable. matched: src/arm9/FUN_020999ec.c
/* Populate an NPC preset's scaled combat stats, class parameter, base level, and skill levels from the data table. */
#include <psz_ui_v5.h>

s32 NpcTable_FillPresetParams(NpcDataTable *table, NpcPresetParamsOut *out_params, s32 preset_idx)
{
    s32 skill_idx;

    if (preset_idx >= 0 && preset_idx < NPC_TABLE_PRESET_COUNT && table->preset_rows) {
        out_params->preset_id = table->preset_rows[preset_idx].preset_id;
        out_params->hp = (table->preset_rows[preset_idx].hp_base * NPC_TABLE_HP_SCALE_FX) >> NPC_TABLE_STAT_FX_SHIFT;
        out_params->pp = table->preset_rows[preset_idx].pp_base;
        out_params->atp = table->preset_rows[preset_idx].atp_base;
        out_params->dfp = (table->preset_rows[preset_idx].dfp_base * NPC_TABLE_DFP_SCALE_FX) >> NPC_TABLE_STAT_FX_SHIFT;
        out_params->ata = table->preset_rows[preset_idx].ata_base;
        out_params->evp = table->preset_rows[preset_idx].evp_base;
        out_params->mst = table->preset_rows[preset_idx].mst_base;
        out_params->lck = table->preset_rows[preset_idx].lck_base;
        out_params->class_param = table->preset_rows[preset_idx].class_param;
        out_params->base_level = table->mag_seed;
        for (skill_idx = 0; skill_idx < NPC_TABLE_PARAM_COPY_COUNT; skill_idx++)
            out_params->skill_levels[skill_idx] = table->slot_levels[preset_idx];
        return 1;
    }
    return 0;
}
