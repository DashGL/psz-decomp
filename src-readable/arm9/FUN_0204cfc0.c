// FUN_0204cfc0 - readable. matched: src/arm9/FUN_0204cfc0.c
/* Update a thrown slicer projectile along its curved arc, refresh its circle hitbox, and dispatch overlap hits. */
#include "psz_arm9_final_b.h"

int SlicerProj_Update(FbSlicerObj *slicer)
{
    if (slicer->model_obj) {
        FbVec3U32 world_pos;
        FbMat33U32 spin_rot;
        FbVec3U32 prev_pos;
        char *owner = 0;

        world_pos.x = 0;
        world_pos.y = 0;
        world_pos.z = 0;
        FbMtx33_Identity(&spin_rot);
        prev_pos = slicer->cur_pos;
        owner = FbEntity_LookupById(slicer->owner_id);
        if (owner) {
            FbVec3U32 anchor_pos = FB_FX_VEC3_OFF(owner, 156);

            if (FB_LP_PTR(owner, 140)) {
                FbTransform43 joint_mtx;
                FbMat33U32 joint_rot;

                FbModel_GetNodeTransform(FB_LP_PTR(owner, 140), 8, &joint_mtx, &joint_rot);
                anchor_pos.x = joint_mtx.w[9];
                anchor_pos.y = joint_mtx.w[10];
                anchor_pos.z = joint_mtx.w[11];
                FbSlicer_CalcArcPos(slicer, &anchor_pos);
            }
            {
                FbVec3U32 spin_offset;

                FbSlicer_CalcSpinOffset(slicer, &spin_offset, &spin_rot);
                world_pos.x = anchor_pos.x - spin_offset.x;
                world_pos.y = anchor_pos.y + spin_offset.y;
                world_pos.z = anchor_pos.z - spin_offset.z;
            }
        }

        if (!slicer->draw_mode || slicer->draw_mode == 2) {
            FbG3d_SetTranslate(&world_pos);
            FbG3d_ApplyMat33(&spin_rot);
            FbG3d_FlushPosition();
            FbVec3_CopyInto(&slicer->cur_pos, &world_pos);
            FbVec3_CopyInto(slicer->model_obj + 108, &world_pos);
        }

        slicer->cur_step++;
        if (slicer->cur_step > slicer->total_steps) {
            if (slicer->outbound_mode) {
                slicer->outbound_mode = 0;
                slicer->total_steps = -1;
                slicer->cur_step = 0;
                FbVec3_CopyInto(&slicer->origin_pos, &slicer->cur_pos);
                slicer->flip_arc = !slicer->flip_arc;
                FbSlicer_AdvanceTarget(slicer);
            } else if (owner) {
                char *weapon_holder = FB_LP_PTR(owner, 432);

                if (weapon_holder && FB_LP_PTR(weapon_holder, 20))
                    FbWeaponCtrl_OnSlicerReturn(FB_LP_PTR(weapon_holder, 20));
            }
        }

        if (slicer->col_handle != ~0u) {
            FbVec3U32 probe_pos;
            u32 hit_req[13], plane[2];
            int dx, dz, abs_x, abs_z, scale_fac, cur_z, cur_x;

            plane[0] = slicer->cur_pos.x;
            plane[1] = slicer->cur_pos.z;
            FbColShape_InitCircle(slicer->col_shape, plane, slicer->col_radius);
            FbColSys_UpdateShape(FbColSys_Get(), slicer->col_handle, 0, slicer->col_shape);
            {
                int old_x = prev_pos.x;
                int old_z = prev_pos.z;

                cur_x = slicer->cur_pos.x;
                dx = cur_x - old_x;
                cur_z = slicer->cur_pos.z;
                dz = cur_z - old_z;
                abs_x = dx;
                if (dx < 0)
                    abs_x = -dx;
                abs_z = dz;
                if (dz < 0)
                    abs_z = -dz;
                scale_fac = (slicer->col_radius * 2) / (abs_x + abs_z);
                probe_pos.x = cur_x + dx * scale_fac;
                probe_pos.y = 0;
                probe_pos.z = cur_z + dz * scale_fac;
            }
            if (!FbField_QueryTile(&probe_pos, 256))
                slicer->left_bounds = 1;
            else if (slicer->left_bounds)
                slicer->wall_blocked = 1;
            if (slicer->target_ids[slicer->target_idx] >= 0)
                slicer->wall_blocked = 0;
            owner = FbEntity_LookupById(slicer->owner_id);
            if (owner)
                owner[329] = slicer->wall_blocked;
            if (!slicer->hit_resolved) {
                FbHitReq_Init(hit_req);
                hit_req[0] = slicer->owner_id;
                hit_req[1] = slicer->col_handle;
                hit_req[2] = slicer->cur_pos.y;
                hit_req[3] = slicer->attack_kind;
                hit_req[7] = 1;
                slicer->hit_resolved = Hitbox_DispatchOverlaps(hit_req);
                if (slicer->hit_resolved) {
                    if (slicer->target_idx < 2)
                        slicer->hit_resolved = 0;
                    else
                        slicer->target_idx = 0;
                }
            }
            if (owner)
                owner[329] = 0;
        }
    }
    return 1;
}
