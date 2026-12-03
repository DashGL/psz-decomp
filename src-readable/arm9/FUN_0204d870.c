// FUN_0204d870 - readable. matched: src/arm9/FUN_0204d870.c
/* Spawn one or two Mag charge orb effects positioned on the owner's model node or base position. */
#include "psz_arm9_final_b.h"

void MagFx_SpawnChargeOrbs(FbMagFxHolder *holder, FbWeaponKey4 *item_key)
{
    int orb_count = 1, orb_idx, is_dual;
    u32 fx_desc[25];
    FbVec3S32 positions[2];
    FbMat43S32 node_mtx;

    if (!holder->owner)
        return;
    FbMat33S32 node_rot;
    FbVec3S32 sampled, delta_a, delta_b, zero_v, scale_v;
    FbWeaponKey4 key_a, key_b, key_c, key_d;

    orb_count = 1;
    is_dual = 1;
    key_a = *item_key;
    if (!FbItemKey_IsCategory(&key_a, 10)) {
        key_b = *item_key;
        if (!FbItemKey_IsCategory(&key_b, 17))
            is_dual = 0;
    }

    if (is_dual) {
        char *owner_actor;

        orb_count = 2;
        owner_actor = FbEntity_LookupById(FB_S32_AT(holder->owner, 232));
        if (owner_actor) {
            char *model_obj = FB_LP_PTR(owner_actor, 140);

            if (model_obj) {
                int off_y = 0, off_x = 0, off_z = 0;

                key_c = *item_key;
                if (FbItemKey_IsCategory(&key_c, 10)) {
                    off_y = 2048;
                    off_x = -2048;
                    off_z = 1536;
                } else {
                    key_d = *item_key;
                    if (FbItemKey_IsCategory(&key_d, 17)) {
                        off_y = 2816;
                        off_x = -1024;
                        off_z = 0;
                    }
                }
                FbModel_GetNodeTransform(model_obj, 2, &node_mtx, &node_rot);
                delta_a.x = off_x;
                delta_a.y = off_y;
                delta_a.z = off_z;
                FbFx_ComputeAttachedPos(&sampled, &node_mtx, &node_rot, &delta_a);
                positions[0] = sampled;
                delta_b.x = off_x;
                delta_b.y = -off_y;
                delta_b.z = off_z;
                FbFx_ComputeAttachedPos(&sampled, &node_mtx, &node_rot, &delta_b);
                positions[1] = sampled;
            }
        }
    }

    if (orb_count == 1) {
        positions[0] = *(FbVec3S32 *)FB_ADD_BYTES(holder->owner, 92);
        zero_v.x = 0;
        zero_v.y = 0;
        zero_v.z = 0;
        positions[1] = zero_v;
    }

    for (orb_idx = 0; orb_idx < orb_count; orb_idx++) {
        FbFxDesc_Init(fx_desc);
        *(FbVec3S32 *)FB_ADD_BYTES(fx_desc, 32) = positions[orb_idx];
        fx_desc[21] = 0;
        scale_v.x = 2048;
        scale_v.y = 2048;
        scale_v.z = 2048;
        *(FbVec3S32 *)FB_ADD_BYTES(fx_desc, 44) = scale_v;
        fx_desc[17] = 0;
        fx_desc[18] = 22;
        fx_desc[19] = ~0u;
        holder->effects[orb_idx] = FbEffect_Spawn(fx_desc, 0, 0);
        if (holder->effects[orb_idx]) {
            char *fx = holder->effects[orb_idx];

            FB_FX_SET_DONE_CB(fx, FbMagFx_OnOrbDone);
            FB_LP_PTR(fx, 244) = holder;
            FB_S32_AT(fx, 248) = orb_idx;
        }
    }
}
