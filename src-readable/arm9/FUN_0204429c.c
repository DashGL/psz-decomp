// FUN_0204429c - readable. matched: src/arm9/FUN_0204429c.c
/* Register and update an enemy's collision hitboxes from root, actor, or sampled model-node transforms. */
#include "psz_arm9_final_b.h"

void Enemy_UpdateHitboxes(char *enemy)
{
    FbVec3S32 defaults;
    int col_desc[13];
    int hb_idx = 0;
    FbMat43S32 node_mtx;
    FbMat33S32 node_rot;
    FbVec3S32 point, axis, direction, cross;
    int shape[9], params[2], center[2];
    int base_x, base_z, yaw, dx, dz, flag;
    FbHitboxEntry *entry;

    {
        int active = FB_VOL_S32_BIT(enemy, 148, 2);

        if (!active || (FB_S32_AT(enemy, 148) & 0x20000))
            return;
    }

    for (hb_idx = 0; hb_idx < FB_S32_AT(enemy, 164); hb_idx++) {
        entry = &((FbHitboxEntry *)FB_LP_PTR(enemy, 160))[hb_idx];
        {
            int inactive = FB_VOL_S16_BIT_ZERO(entry, 32, 1);

            if (inactive)
                continue;
        }
        if (entry->col_handle == -1) {
            defaults = g_FbHitboxDefaultsData;
            {
                int flat = FB_VOL_S16_BIT_NZ(entry, 32, 4);

                if (flat)
                    defaults.z = 0;
            }
            FbMem_ZeroBytes(params, 8);
            params[1] = FB_S32_AT(enemy, 12);
            {
                int opt = FB_VOL_S16_BIT_NZ(entry, 32, 2);

                flag = FB_SELECT_BOOL(opt);
            }
            FbColDesc_Init(col_desc);
            col_desc[2] = entry->col_height;
            col_desc[1] |= flag;
            col_desc[0] = entry->col_group;
            FbColDesc_SetType(col_desc, 4);
            entry->col_handle = FbColSys_Register(FbColSys_Get(), col_desc, 1, &defaults, params);
        }

        switch (entry->attach_mode) {
        case 0:
            base_x = 0;
            base_z = 0;
            yaw = 0;
            break;
        case 1:
            base_x = FB_S32_AT(enemy, 56);
            base_z = FB_S32_AT(enemy, 64);
            yaw = FB_LP_U16(enemy, 68);
            break;
        case 2:
            FbModel_GetNodeTransform(((FbModelPart *)FB_LP_PTR(enemy, 152))[entry->part_index].model, entry->node_index, &node_mtx, &node_rot);
            FbMem_ZeroBytes(&point, 12);
            FbMtx43_MultVec(&point, &node_mtx, &point);
            base_x = point.x;
            base_z = point.z;
            axis = g_FbHitboxForwardAxisData;
            FbMtx33_MultVec(&axis, &node_rot, &direction);
            direction.y = 0;
            if (!direction.x && !direction.z) {
                direction.x = axis.x;
                direction.y = axis.y;
                direction.z = axis.z;
            }
            FbVec_Normalize(&direction, &direction);
            yaw = FbMath_AcosIdx(direction.z);
            FbVec_CrossProduct(&axis, &direction, &cross);
            if (cross.y < 0)
                yaw = FB_U16(65536 - yaw);
            break;
        default:
            base_x = 0;
            base_z = 0;
            yaw = 0;
            break;
        }

        dx = entry->offset_x;
        dz = entry->offset_z;
        if (yaw && (dx || dz))
            FB_ROTATE_XZ_FX(dx, dz, yaw);
        center[0] = base_x + dx;
        center[1] = base_z + dz;

        switch (entry->shape_kind) {
        case 0:
            FbColShape_InitCircle(shape, center, entry->shape_arg_a);
            break;
        case 1:
            FbColShape_InitBox(shape, center, entry->shape_arg_a, entry->shape_arg_b, FB_U16(entry->shape_yaw + yaw));
            break;
        }
        FbColSys_UpdateShape(FbColSys_Get(), entry->col_handle, 0, shape);
    }
}
