// FUN_02035960 - readable. matched: src/arm9/FUN_02035960.c
/* Populate an enemy attack descriptor from its attack row, buffed stats, and optional technique metadata. */
#include "psz_arm9_final_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void Enemy_BuildAttackDesc(FbAttackActor *actor, FbAttackDesc *attack_out, int attack_index)
{
    FbAttackRow *row = FbEnemy_GetAttackRow(actor, actor->info->entries[attack_index].row_id);
    u32 *owner_id_ptr = &actor->owner_id;
    FbAttackStatBlock *stats = &actor->stats;
    u8 tech_data[6];
    int base_val, spread, use_alt;

    attack_out->header_flag = 0;
    if (!row->attack_mode) {
        attack_out->attack_kind = 0;
        base_val = stats->atp_min;
        spread = stats->atp_max - base_val;
        if (!spread)
            spread = 1;
        attack_out->rolled_stat = FB_U32(base_val) + FbAttack_RandomRange(spread);
        attack_out->rolled_stat = FB_FX_MUL_ROUND(attack_out->rolled_stat, FbBuffMgr_GetMultiplier(actor->buff_mgr, 0));
        attack_out->power = row->base_power;
        attack_out->accuracy = stats->ata;
        attack_out->accuracy = FB_FX_MUL_ROUND(attack_out->accuracy, FbBuffMgr_GetMultiplier(actor->buff_mgr, 0));
        attack_out->secondary_power = row->secondary_power;
        attack_out->crit_rate = stats->crit_rate;
    } else {
        attack_out->attack_kind = 2;
        base_val = stats->mst_min;
        spread = stats->mst_max - base_val;
        if (!spread)
            spread = 1;
        attack_out->rolled_stat = FB_U32(base_val) + FbAttack_RandomRange(spread);
        attack_out->rolled_stat = FB_FX_MUL_ROUND(attack_out->rolled_stat, FbBuffMgr_GetMultiplier(actor->buff_mgr, 0));
        attack_out->power = row->base_power;
    }

    attack_out->owner_id = *owner_id_ptr;
    if (row->attack_mode != 2) {
        attack_out->element_type = row->element_type;
        attack_out->status_kind = row->status_kind;
        attack_out->status_level = row->status_level;
        attack_out->status_rate = row->status_rate;
        if (!attack_out->status_level)
            attack_out->status_level = 3;
        attack_out->knockback_a = row->knockback_a;
        attack_out->knockback_b = row->knockback_b;
    } else {
        FbTechMetaEntry *meta = FB_TECH_META_AT(row->tech_meta_idx);
        int tech_group = meta->tech_group;
        u8 *tech_rec;

        use_alt = 1;
        if (!meta->alt_flag)
            use_alt = 0;
        base_val = meta->status_kind;
        tech_rec = FbTechTable_Lookup(tech_group, row->tech_level);
        if (use_alt)
            FbTechData_Copy6(tech_data, FB_TECH_ALT_SLICE(tech_rec));
        else
            FbTechData_Copy6(tech_data, tech_rec);
        attack_out->element_type = meta->element_type;
        if (base_val != -1) {
            attack_out->status_kind = base_val;
            attack_out->status_level = tech_data[4];
            attack_out->status_rate = tech_data[5];
        }
        attack_out->power = (attack_out->power * tech_data[0]) / 100u;
    }

    attack_out->hit_flag = row->hit_flag;
    actor->OnAttackBuilt(attack_out, attack_index);
}

#ifdef __cplusplus
}
#endif
