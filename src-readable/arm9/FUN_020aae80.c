// FUN_020aae80 - readable. matched: src/arm9/FUN_020aae80.c
// Recomputes lock-on range, cone angle, target count, enable flag, and PP cost
// for one action palette slot based on the equipped weapon, photon art, or technique.
#include "psz_arm9_final_c.h"

void FUN_020aae80(FcPaletteSlotActor *actor, int row, int slot) {
    int palette_cmd;

    if (row >= 2 || slot >= 3)
        return;

    palette_cmd = FC_HudGetPaletteAction(FC_HudMgrGetInstance(), row, slot);
    switch (palette_cmd) {
    case 0:
        break;
    case 1:
    case 2: {
        FcWeaponRangeInfo info;
        if (FC_WeaponGetMultiHitInfo(actor->participant_id, actor->equip_key, &info) == 1) {
            int count;
            u8 *pa_rule;
            actor->lock_range[row][slot] = info.base_range << 9;
            switch (actor->action_state) {
            case 12: {
                u8 category = actor->equip_key[1];
                int pa_id = FC_ActorGetActivePaId(actor);
                pa_rule = FC_PhotonArtStatsFind(category, pa_id);
                count = info.base_targets + FC_AS_S8(pa_rule[3]);
                actor->lock_range[row][slot] = pa_rule[5] << 9;
                actor->lock_angle[row][slot] = FC_DEG_TO_ANGLE(pa_rule[6]);
                break;
            }
            case 10:
                actor->lock_angle[row][slot] = info.angle_combo1;
                count = info.base_targets;
                break;
            case 11:
                actor->lock_angle[row][slot] = info.angle_combo2;
                count = info.base_targets;
                break;
            default:
                actor->lock_angle[row][slot] = info.angle_base;
                count = info.base_targets;
                break;
            }
            if (count <= 0)
                count = 1;
            else if (count >= 7)
                count = 6;
            if (actor->lock_range[row][slot] <= 0) {
                actor->lock_range[row][slot] = 1;
                actor->slot_enabled[row][slot] = 0;
            }
            actor->target_count[row][slot] = FC_AS_U8(count);
            actor->slot_enabled[row][slot] = 1;
            {
                u8 category = actor->equip_key[1];
                int pa_id = FC_ActorGetActivePaId(actor);
                pa_rule = FC_PhotonArtStatsFind(category, pa_id);
            }
            if (actor->equip_flags & 15)
                actor->pp_cost[row][slot] = 10 * pa_rule[4];
            else
                actor->pp_cost[row][slot] = 0;
        } else {
            u8 *pa_rule;
            actor->lock_range[row][slot] = 8192;
            actor->lock_angle[row][slot] = 12288;
            actor->target_count[row][slot] = 1;
            actor->slot_enabled[row][slot] = 1;
            pa_rule = FC_PhotonArtStatsFind(0, 1);
            actor->pp_cost[row][slot] = 10 * pa_rule[4];
        }
        break;
    }
    case 3: {
        FcWeaponRangeInfo info;
        if (FC_WeaponGetMultiHitInfo(actor->participant_id, actor->equip_key, &info) == 1) {
            u8 category = actor->equip_key[1];
            int pa_id = FC_ActorGetActivePaId(actor);
            u8 *pa_rule = FC_PhotonArtStatsFind(category, pa_id);
            int count;
            actor->lock_range[row][slot] = pa_rule[5] << 9;
            if (actor->lock_range[row][slot] <= 0) {
                actor->lock_range[row][slot] = 1;
                actor->slot_enabled[row][slot] = 0;
            }
            actor->lock_angle[row][slot] = FC_DEG_TO_ANGLE(pa_rule[6]);
            if (actor->equip_flags & 15)
                actor->pp_cost[row][slot] = 10 * pa_rule[4];
            else
                actor->pp_cost[row][slot] = 0;
            count = info.base_targets + FC_AS_S8(pa_rule[3]);
            if (count <= 0)
                count = 1;
            else if (count >= 7)
                count = 6;
            actor->target_count[row][slot] = FC_AS_U8(count);
            actor->slot_enabled[row][slot] = 1;
        } else {
            u8 *pa_rule = FC_PhotonArtStatsFind(0, 1);
            actor->target_count[row][slot] = FC_AS_S8(pa_rule[3]) + 1;
            actor->slot_enabled[row][slot] = 1;
            actor->lock_range[row][slot] = pa_rule[5] << 9;
            if (actor->lock_range[row][slot] <= 0) {
                actor->lock_range[row][slot] = 1;
                actor->slot_enabled[row][slot] = 0;
            }
            actor->lock_angle[row][slot] = FC_DEG_TO_ANGLE(pa_rule[6]);
            actor->pp_cost[row][slot] = 10 * pa_rule[4];
        }
        break;
    }
    case 15:
    case 17:
    case 19:
    case 21: {
        int level = FC_ActorGetTechLevel(actor, palette_cmd);
        if (level > 0 && level <= 15) {
            FcTechDiskReq *tech_rule = FC_TechDiskReqFind(FC_ActorGetTechId(actor, palette_cmd), level);
            actor->lock_range[row][slot] = tech_rule->bytes[2] << 12;
            actor->lock_angle[row][slot] = 0;
            actor->target_count[row][slot] = 0;
            actor->slot_enabled[row][slot] = 0;
            actor->pp_cost[row][slot] = 10 * tech_rule->bytes[13];
        }
        break;
    }
    case 5:
    case 7:
    case 9:
    case 11:
    case 13:
    case 23:
    case 25: {
        int level = FC_ActorGetTechLevel(actor, palette_cmd);
        if (level > 0 && level <= 15) {
            FcTechDiskReq *tech_rule = FC_TechDiskReqFind(FC_ActorGetTechId(actor, palette_cmd), level);
            actor->lock_range[row][slot] = tech_rule->bytes[2] << 12;
            actor->slot_enabled[row][slot] = 1;
            if (palette_cmd == 5) {
                actor->lock_angle[row][slot] = 0x1c71;
                actor->target_count[row][slot] = 1;
            } else if (palette_cmd == 7) {
                actor->lock_angle[row][slot] = 0x0aaa;
                actor->target_count[row][slot] = 7;
            } else if (palette_cmd == 9) {
                actor->lock_angle[row][slot] = 0x5772;
                actor->target_count[row][slot] = 1;
            } else if (palette_cmd == 11) {
                actor->lock_angle[row][slot] = 0x4000;
                actor->target_count[row][slot] = 1;
            } else if (palette_cmd == 13) {
                actor->lock_angle[row][slot] = 0x1c71;
                actor->target_count[row][slot] = 1;
            } else {
                actor->lock_angle[row][slot] = 0x2aaa;
                actor->target_count[row][slot] = 1;
            }
            if (actor->lock_range[row][slot] <= 0) {
                actor->lock_range[row][slot] = 0;
                actor->slot_enabled[row][slot] = 0;
            }
            actor->pp_cost[row][slot] = 10 * tech_rule->bytes[13];
        }
        break;
    }
    case 6:
    case 8:
    case 10:
    case 12:
    case 14:
    case 16:
    case 18:
    case 20:
    case 22:
    case 24:
    case 26: {
        int level = FC_ActorGetTechLevel(actor, palette_cmd);
        if (level > 0 && level <= 15) {
            FcTechDiskReq *tech_rule = FC_TechDiskReqFind(FC_ActorGetTechId(actor, palette_cmd), level);
            actor->lock_range[row][slot] = tech_rule->bytes[8] << 12;
            actor->slot_enabled[row][slot] = 1;
            if (palette_cmd == 6) {
                actor->lock_angle[row][slot] = 0x0e38;
                actor->target_count[row][slot] = 7;
            } else if (palette_cmd == 8) {
                actor->lock_angle[row][slot] = 0x04bd;
                actor->target_count[row][slot] = 7;
            } else if (palette_cmd == 10) {
                actor->lock_angle[row][slot] = 0x4000;
                actor->target_count[row][slot] = 7;
            } else if (palette_cmd == 12) {
                actor->lock_angle[row][slot] = 0x8000;
                actor->target_count[row][slot] = 7;
            } else if (palette_cmd == 14) {
                actor->lock_angle[row][slot] = 0x0e38;
                actor->target_count[row][slot] = 7;
            } else {
                actor->lock_angle[row][slot] = 0x8000;
                actor->target_count[row][slot] = 7;
            }
            if (actor->lock_range[row][slot] <= 0) {
                actor->lock_range[row][slot] = 4096;
                actor->slot_enabled[row][slot] = 0;
            }
            actor->pp_cost[0][slot] = 10 * tech_rule->bytes[13];
        }
        break;
    }
    default:
        actor->lock_range[row][slot] = 4096;
        actor->lock_angle[row][slot] = 0;
        actor->target_count[row][slot] = 0;
        actor->slot_enabled[row][slot] = 0;
        actor->pp_cost[row][slot] = 0;
        break;
    }
    FC_ActorRefreshPaletteRanges(actor);
}
