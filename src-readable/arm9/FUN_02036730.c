// FUN_02036730 - readable. matched: src/arm9/FUN_02036730.c
/* Resolve an entity anchor's world position from either root pos+yaw (mode 0) or a bone matrix (mode 1) plus local offset. */
#include "psz_game_v9.h"

s32 Entity_ResolveAnchorWorldPos(G9AnchorEntity *entity, VecFx32 *out_pos)
{
    G9AnchorDesc *anchor = &(*entity->spec_ref)->anchor;
    s32 has_offset = (anchor->local_off.x != 0 || anchor->local_off.y != 0 || anchor->local_off.z != 0);
    MtxFx33 rot_mtx;
    MtxFx43 bone_mtx;
    VecFx32 origin, local_adj, temp_pos;
    *out_pos = g_G9ZeroVec3;
    if (has_offset)
        MTX_Identity33_(&rot_mtx);
    switch (anchor->mode) {
    case G9_ANCHOR_MODE_ROOT:
        *out_pos = entity->pos;
        if (has_offset) {
            s32 trig_idx = entity->yaw >> 4;
            G9Mtx_RotY33(&rot_mtx, g_G9TrigTable[trig_idx * 2], g_G9TrigTable[trig_idx * 2 + 1]);
        }
        break;
    case G9_ANCHOR_MODE_BONE: {
        s32 bone_idx = anchor->bone_idx;
        s32 slot_idx = anchor->slot_idx;
        G9AnimModelSlot *slot = &entity->model_slots[slot_idx];
        void *model_obj;
        s32 not_ready = 1;
        if (slot->flags & G9_MODEL_SLOT_FLAG_READY)
            not_ready = 0;
        if (not_ready)
            return 0;
        model_obj = slot->model_obj;
        if (G9Model_GetBoneMatrix(model_obj, G9_AS_U32(bone_idx), &bone_mtx, has_offset ? &rot_mtx : 0)) {
            crt_clear(G9_AS_U8_PTR(&origin), sizeof(VecFx32));
            MTX_MultVec43(&origin, &bone_mtx, &origin);
            vec3_copy(&temp_pos, &origin);
            *out_pos = temp_pos;
        } else
            return 0;
        break;
    }
    default:
        return 0;
    }
    if (has_offset) {
        vec3_set(&local_adj, anchor->local_off.x, anchor->local_off.y, anchor->local_off.z);
        MTX_MultVec33(&local_adj, &rot_mtx, &local_adj);
        G9Vec3_AddInPlace(out_pos, &local_adj);
    }
    return 1;
}
