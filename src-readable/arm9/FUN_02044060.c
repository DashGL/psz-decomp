// FUN_02044060 - readable. matched: src/arm9/FUN_02044060.c
/* Rebuild model part slot bindings, offsets, bone indices, and scale vectors from the part table. */
#include <psz_stage_v5.h>

void ModelPartList_RebuildSlotsV5(ModelPartListV5 *part_list)
{
    ModelPartTableV5 *part_tbl = part_list->table;
    s32 part_idx;

    part_list->part_count = part_tbl->count;
    for (part_idx = 0; part_idx < part_list->part_count; part_idx++) {
        ModelPartSrcV5 *src_entry = &part_tbl->entries[part_idx];
        ModelPartSlotV5 *dst_slot = &part_list->slots[part_idx];
        u32 scale_fx = part_list->table->hdr->scale_fx;

        if (scale_fx != FX32_ONE) {
            VecFx32 scale_vec;
            vec3_set(&scale_vec, scale_fx, scale_fx, scale_fx);
            part_list->scale_vec = scale_vec;
            Model3D_SetScaleVecV5(dst_slot->model, &part_list->scale_vec);
        }
        switch (src_entry->bind_kind) {
        case 0: {
            VecFx32 offset_vec;
            dst_slot->bind_kind = 0;
            vec3_set(&offset_vec, src_entry->ox, src_entry->oy, src_entry->oz);
            dst_slot->offset = offset_vec;
            dst_slot->yaw = src_entry->yaw;
            break;
        }
        case 1:
            dst_slot->bind_kind = 1;
            break;
        case 2:
            dst_slot->bind_kind = 2;
            dst_slot->bone_a = src_entry->bone_a;
            dst_slot->bone_b = src_entry->bone_b;
            break;
        }
    }
}
