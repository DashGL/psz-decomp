// FUN_020819d8 - readable. matched: src/arm9/FUN_020819d8.c
//
// Instantly snaps all pending item-box drops into their final radial ring
// landing positions, zeroes item spin rates, and marks scatter complete.

#include "psz_arm9_final_c.h"

void FC_ItemBoxInstantScatter(FcItemBoxFull *box)
{
    int half_high, half_low, idx;
    u8 area_key[4];

    if (!FC_ENUM_BOOL(*box->state_bits & 8) || FC_ENUM_BOOL(*box->state_bits & 4))
        return;
    box->drop_count = FC_DropTableGetCount(box->drop_cfg[9]);
    half_high = box->drop_count / 2 + box->drop_count % 2;
    half_low = box->drop_count / 2 - 1;
    FC_StageReadAreaKey(area_key, FC_STAGE_AREA_STATE->area_key);
    for (idx = 0; idx < box->drop_count; idx++) {
        FcDropEntitySlot *slot = FC_FieldDropFindSlot(FC_FieldDropMgrGet(), area_key, box->drop_slot_base - idx);
        if (slot && slot->sub) {
            FcDropEntitySub *drop = slot->sub;
            VecFx32 pos = box->pos;
            int count = box->drop_count;
            if (count > 7) {
                if (idx < half_low) {
                    int step = (65536 / half_low) * (idx + 1);
                    u16 angle = FC_AS_U16(step + box->yaw);
                    if (angle > 49152)
                        angle = FC_AS_U16(angle - 49152);
                    else
                        angle = FC_AS_U16(angle + 16384);
                    {
                        int trig_v = FC_FX_MUL_ROUND(FC_SinCosTableDat[(FC_AS_INT(angle) >> 4) * 2 + 1], 328);
                        int off_x = trig_v * 22;
                        off_x += pos.x;
                        pos.x = off_x;
                        trig_v = FC_FX_MUL_ROUND(FC_SinCosTableDat[(FC_AS_INT(angle) >> 4) * 2], 328);
                        int off_z = trig_v * 22;
                        off_z += pos.z;
                        pos.z = off_z;
                    }
                } else {
                    int step = (65536 / (half_high + 1)) * (idx + 1);
                    u16 angle = FC_AS_U16(step + box->yaw);
                    {
                        int trig_v = FC_FX_MUL_ROUND(FC_SinCosTableDat[(FC_AS_INT(angle) >> 4) * 2 + 1], 451);
                        int off_x = trig_v * 27;
                        off_x += pos.x;
                        pos.x = off_x;
                        trig_v = FC_FX_MUL_ROUND(FC_SinCosTableDat[(FC_AS_INT(angle) >> 4) * 2], 451);
                        int off_z = trig_v * 27;
                        off_z += pos.z;
                        pos.z = off_z;
                    }
                }
            } else {
                u16 angle = FC_AS_U16(65536 - box->yaw);
                if (count != 1) {
                    int step = (65536 / count) * (idx + 1);
                    angle = FC_AS_U16(step + box->yaw);
                }
                {
                    int trig_v = FC_FX_MUL_ROUND(FC_SinCosTableDat[(FC_AS_INT(angle) >> 4) * 2 + 1], 328);
                    int off_x = trig_v * 22;
                    off_x += pos.x;
                    pos.x = off_x;
                    trig_v = FC_FX_MUL_ROUND(FC_SinCosTableDat[(FC_AS_INT(angle) >> 4) * 2], 328);
                    int off_z = trig_v * 22;
                    off_z += pos.z;
                    pos.z = off_z;
                }
            }
            drop->pos = pos;
        }
        box->spin_rates[idx] = 0;
    }
    *box->state_bits |= 4;
}
