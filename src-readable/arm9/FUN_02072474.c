// FUN_02072474 - readable. matched: src/arm9/FUN_02072474.c
//
// Updates all active hitbox entries on an owner controller: lazily registers
// collision handles, updates circle/box shapes when dirty, ticks per-target
// hit cooldowns, and dispatches combat hits for overlapping contacts.

#include "psz_arm9_final_c.h"

static inline int hitbox_ctrl_active(FcHitboxCtrl *ctrl)
{
    return FC_SELECT_BOOL(ctrl->active_flags & 4);
}

#ifdef __cplusplus
extern "C" {
#endif

void HitboxCtrl_Update(FcHitboxCtrl *ctrl)
{
    int param_buf[3], init_desc[13], shape_buf[9], owner_buf[2], center_xy[2];
    int entry_idx = 0;
    FcHitboxEntry *entry;
    int slot_idx;
    FcContactNode *node;
    int hit_any = 0;
    FcContactData *contact;
    int src_id, dst_id, ready;

    if (!hitbox_ctrl_active(ctrl))
        return;
    for (entry_idx = 0; entry_idx < ctrl->entry_count; ++entry_idx) {
        entry = ctrl->entries + entry_idx;
        if (!(entry->flags & 1))
            continue;
        if (entry->handle == -1) {
            FC_MemZero(param_buf, 12);
            param_buf[1] = entry->parameter;
            FC_MemZero(owner_buf, 8);
            owner_buf[1] = ctrl->owner_id;
            FC_ColInitDesc(init_desc);
            init_desc[0] = entry->attack;
            FC_ColSetMask(init_desc, 8);
            entry->handle = FC_ColMgrRegister(FC_ColMgrGetInstance(), init_desc, 1, param_buf, owner_buf);
            FC_ColMgrSetGroup(FC_ColMgrGetInstance(), entry->handle, 2);
        }
        if (entry->flags & 2) {
            u16 yaw_angle;
            center_xy[0] = entry->center[0];
            center_xy[1] = entry->center[1];
            yaw_angle = entry->angle;
            switch (entry->shape) {
            case 0:
                FC_ColShapeMakeCircle(shape_buf, center_xy, entry->width);
                break;
            case 1:
                FC_ColShapeMakeBox(shape_buf, center_xy, entry->width, entry->height,
                                   FC_AS_U16(entry->rotation + yaw_angle));
                break;
            }
            FC_ColMgrUpdateShape(FC_ColMgrGetInstance(), entry->handle, 0, shape_buf);
            entry->flags &= ~2;
        }
        for (slot_idx = 0; FC_AS_UINT(slot_idx) < 5; ++slot_idx)
            if (entry->remaining[slot_idx] > 0)
                --entry->remaining[slot_idx];
        if (FC_HitboxOwnerBusy(ctrl->state_ctx) == 1)
            continue;
        node = FC_ColMgrGetContacts(FC_ColMgrGetInstance(), entry->handle);
        hit_any = 0;
        while (node) {
            contact = &node->contact;
            if (contact->contact_flags & 1) {
                src_id = ctrl->owner_id;
                dst_id = contact->target_id;
                if (FC_ActorIdIsPlayer(dst_id))
                    ready = entry->remaining[dst_id] <= 0;
                else
                    ready = entry->remaining[4] <= 0;
                if (ready && (src_id != dst_id || (entry->flags & 4))) {
                    FC_CombatApplyHit(src_id, entry->attack, dst_id, contact->hit_param, 0);
                    if (FC_ActorIdIsPlayer(dst_id))
                        entry->remaining[dst_id] = entry->cooldown;
                    else
                        entry->remaining[4] = entry->cooldown;
                    hit_any = 1;
                }
            }
            node = node->next;
        }
        if (hit_any)
            ++entry->hits;
    }
}

#ifdef __cplusplus
}
#endif
