// FUN_0207ca00 - readable. matched: src/arm9/FUN_0207ca00.c
/* Tick a following hazard trap, track its target's world position plus +1.0 Y onto itself and child FX, and submit hit. */
#include "psz_game_v8.h"

int HazardTrap_TickFollower(G8FollowTrapObj *trap)
{
    int base_status = G8Hazard_BaseTick(trap);
    int has_target;
    VecFx32 target_pos;
    G8HazardEventDesc evt_desc;
    if (!base_status && G8Hazard_IsActive(trap)) {
        VecFx32 lifted_child, up_child, lifted_self;
        if (trap->child_fx) {
            VecFx32 up_self;
            target_pos.x = 0;
            target_pos.y = 0;
            target_pos.z = 0;
            has_target = 0;
            if (trap->target_id != -1)
                has_target = G8Target_QueryWorldPos(&target_pos, trap->target_id, trap->target_sub);
            if (has_target) {
                up_child.x = 0;
                up_child.y = FX32_ONE;
                up_child.z = 0;
                G8Vec3_Add(&lifted_child, &target_pos, &up_child);
                trap->child_fx->pos = lifted_child;
                up_self.x = 0;
                up_self.y = FX32_ONE;
                up_self.z = 0;
                G8Vec3_Add(&lifted_self, &target_pos, &up_self);
                trap->pos = lifted_self;
            } else
                trap->child_fx->pos = trap->pos;
        }
        if (trap->col_handle != -1) {
            s32 xz_pair[2];
            xz_pair[0] = trap->pos.x;
            xz_pair[1] = trap->pos.z;
            G8Bounds_BuildFromXZ(trap->bounds_buf, xz_pair, g_G8FollowTrapRadii[trap->radius_tier]);
            G8ColWorld_UpdateShape(G8ColWorld_GetInstance(), trap->col_handle, 0, trap->bounds_buf);
            G8HazardEvent_Init(&evt_desc);
            evt_desc.words[0] = trap->shape_id;
            evt_desc.words[1] = trap->col_handle;
            evt_desc.words[2] = trap->pos.y;
            evt_desc.words[3] = trap->range_val;
            evt_desc.words[4] = trap->owner_tag;
            evt_desc.words[5] = 3;
            evt_desc.words[6] = 16;
            G8HazardEvent_Submit(&evt_desc);
        }
    }
    return base_status;
}
