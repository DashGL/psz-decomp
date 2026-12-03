// FUN_020b90f4 - readable. matched: src/arm9/FUN_020b90f4.c
/* Populate a Photon Blast parameter block (damage, buff, or debuff) from an actor's equipped Mag and chain count. */
#include "psz_arm9_final_d.h"

extern "C" void FdCombat_BuildPhotonBlast(FdBattleActor *actor, FdAttackParam *out, int pb_action)
{
    FdEquipItem weapon, mag, accessory;
    FdPbMagTable *mag_table;
    int sync_val, chain_count;

    mag_table = FdActor_GetPbMagTable(actor);
    if (!mag_table)
        return;
    {
        sync_val = 0;
        chain_count = FdActor_GetChainCount(actor);
        if (!actor->get_weapon(&weapon))
            FdItem_Clear(&weapon);
        if (!actor->get_armor(&mag))
            FdItem_Clear(&mag);
        if (!actor->get_accessory(&accessory))
            FdItem_Clear(&accessory);
        out->is_support = 0;
        out->attack_mode = 3;
        out->pb_power = actor->mag_power_base + FdItem_GetMagPower(&mag);
        out->pb_chain_id = FdActor_GetChainId(actor);
        out->pb_chain_count = chain_count;
        if (!FdItem_IsEmpty(&mag))
            sync_val = ((FD_AS_INT(mag.flags_word) & FD_AS_INT(0xfe000000)) >> 25) & 0x7f;
        switch (pb_action) {
        case 0x23:
            out->pb_dmg_base = 0;
            if (chain_count > 0 && chain_count <= 4) {
                out->pb_dmg_scale = mag_table->dmg_scale[chain_count - 1];
                out->pb_dmg_scale = (out->pb_dmg_scale * sync_val) / 100;
            } else
                out->pb_dmg_scale = 0;
            out->pb_dmg_extra = 0;
            out->hit_level = 3;
            out->pb_kind = 1;
            break;
        case 0x24:
            out->status_type = 2;
            out->status_level = 5;
            {
                int chain_mul = mag_table->buff_chain_mul;
                int sync_mul = mag_table->buff_sync_mul;
                out->status_param = chain_mul * chain_count + sync_mul * sync_val;
            }
            out->status_rate = 100;
            out->status_flag = 1;
            out->hit_level = 2;
            out->pb_kind = 2;
            break;
        case 0x25:
            out->debuff_val = -chain_count;
            out->debuff_rate = 100;
            out->debuff_flag = 1;
            {
                int chain_mul = mag_table->debuff_chain_mul;
                int sync_mul = mag_table->debuff_sync_mul;
                out->debuff_dur = chain_mul * chain_count + sync_mul * sync_val;
            }
            out->pb_kind = 3;
            break;
        }
    }
}
