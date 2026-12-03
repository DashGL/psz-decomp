// FUN_02081118 - readable. matched: src/arm9/FUN_02081118.c
//
// Handles stage item-box actions: bounce/drop intro animations (actions 0/1)
// and opening scatter (action 2), spawning drop items in radial arcs with
// staggered delays and rare-item spin rates.

#include "psz_arm9_final_c.h"

void ItemBox_HandleAction(FcItemBoxObj *box, int action)
{
    VecFx32 sound1, pos1, sound2, pos2;
    u32 item[4];
    VecFx32 pos_b, pos_a, base;
    u8 area_key[4];

    if (action == 0) {
        if (FC_FieldInCutscene())
            return;
        sound1 = box->pos;
        FC_StagePlaySfxAt(0, 9, &sound1);
        base = box->pos;
        pos_a = base;
        pos_b = base;
        vec3_set(&pos1, pos_b.x, box->base_y - 6758, pos_a.z);
        FC_StageObjSetPos(box, &pos1);
        box->fall_speed = 1126;
        FC_ItemBoxStartAnim(box, 1, 0, 4096);
    } else if (action == 1) {
        if (!FC_FieldInCutscene()) {
            sound2 = box->pos;
            FC_StagePlaySfxAt(4, 0, &sound2);
            FC_ItemBoxStartAnim(box, 0, box->base_y + 4096, 6144);
        } else
            box->flags |= 2;
    } else if (action == 2 && !FC_ENUM_BOOL(*box->state_bits & 8)) {
        int idx;

        for (idx = 0; idx < 20; idx++)
            box->spin_rates[idx] = 3640;
        FC_StageReadAreaKey(area_key, FC_StageAreaUnk->area_key);
        box->drop_count = FC_DropTableGetCount(box->drop_cfg[9]);
        if (box->drop_count > 20)
            box->drop_count = 20;
        box->particles = FC_AS_BOX_PARTICLES(FC_VecNewArray(box->drop_count, 20, 0, FC_BoxParticleCtor, 0));
        if (box->particles) {
            int half_high = box->drop_count / 2 + box->drop_count % 2;
            int half_low = box->drop_count / 2 - 1;
            int drop_idx;
            for (drop_idx = 0; drop_idx < box->drop_count; drop_idx++) {
                u64 rand_val;
                int count;
                rand_val = FC_RngStateUnk[1] * FC_RngStateUnk[0] + FC_RngStateUnk[2];
                FC_RngStateUnk[0] = rand_val;
                box->particles[drop_idx].delay = FC_AS_U32(((rand_val >> 32) * 10ULL) >> 32);
                FC_StageObjGetDropPos(&pos2, box);
                if (box->particles[drop_idx].delay >= 2)
                    pos2.y -= 4096;
                count = box->drop_count;
                if (count > 7) {
                    if (drop_idx < half_low) {
                        int step = (65536 / half_low) * (drop_idx + 1);
                        u16 angle = FC_AS_U16(step + box->yaw);
                        short *trig;
                        int vel_z;
                        if (angle > 49152)
                            angle = FC_AS_U16(angle - 49152);
                        else
                            angle = FC_AS_U16(angle + 16384);
                        trig = &FC_SinCosTableUnk[(FC_AS_INT(angle) >> 4) * 2];
                        vel_z = FC_FX_MUL_ROUND(trig[0], 328);
                        box->particles[drop_idx].x = FC_FX_MUL_ROUND(trig[1], 328);
                        box->particles[drop_idx].y = 3277;
                        box->particles[drop_idx].z = vel_z;
                    } else {
                        int step = (65536 / (half_high + 1)) * (drop_idx + 1);
                        u16 angle = FC_AS_U16(step + box->yaw);
                        short *trig = &FC_SinCosTableUnk[(FC_AS_INT(angle) >> 4) * 2];
                        int vel_z = FC_FX_MUL_ROUND(trig[0], 451);
                        box->particles[drop_idx].x = FC_FX_MUL_ROUND(trig[1], 451);
                        box->particles[drop_idx].y = 3686;
                        box->particles[drop_idx].z = vel_z;
                    }
                } else {
                    u16 angle = FC_AS_U16(65536 - box->yaw);
                    short *trig;
                    int vel_z;
                    if (count != 1) {
                        int step = (65536 / count) * (drop_idx + 1);
                        angle = FC_AS_U16(step + box->yaw);
                    }
                    trig = &FC_SinCosTableUnk[(FC_AS_INT(angle) >> 4) * 2];
                    vel_z = FC_FX_MUL_ROUND(trig[0], 328);
                    box->particles[drop_idx].x = FC_FX_MUL_ROUND(trig[1], 328);
                    box->particles[drop_idx].y = 3277;
                    box->particles[drop_idx].z = vel_z;
                }
                if (FC_DropTableReadEntry(box->drop_cfg[9], drop_idx, item)) {
                    char *mgr;
                    FC_FieldDropSpawn(FC_FieldDropMgrGet(), item, &pos2, area_key, box->drop_slot_base - drop_idx);
                    mgr = FC_DropItemMgr;
                    if (mgr) {
                        int kind = FC_DropMgrGetItemKind(mgr, item);
                        int rarity_idx = FC_DropMgrGetItemIndex(mgr, item);
                        if (FC_DropMgrIsRareKind(mgr, kind)) {
                            box->spin_rates[drop_idx] = 7281;
                            box->spin_rates[drop_idx] += 364 * rarity_idx;
                            box->spin_accel[drop_idx] = 91;
                        } else {
                            box->spin_rates[drop_idx] += 364 * rarity_idx;
                            box->spin_accel[drop_idx] = 91;
                        }
                    }
                }
            }
            *box->state_bits |= 8;
        }
    }
}
