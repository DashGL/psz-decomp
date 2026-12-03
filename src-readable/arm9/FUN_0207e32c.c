// FUN_0207e32c - readable. matched: src/arm9/FUN_0207e32c.c
/* Bind a moving hazard trap's component callback once, submit its collision event while active, and step its Y height. */
#include "psz_game_v8.h"

int HazardTrap_TickMover(G8HazardTrapExt *trap)
{
    int base_status = G8Hazard_BaseTick(trap);
    s32 xz_pair[2];
    G8HazardEventDesc evt_desc;
    VecFx32 next_pos;
    if (!base_status) {
        if (!trap->hook_bound && G8_VOL_LOAD_PTR(trap->component)) {
            void *comp = G8_VOL_LOAD_PTR(trap->component);
            if (comp) {
                if (trap->has_hook_flag) {
                    G8Component_SetCallback(comp, G8HazardTrap_OnCallback);
                    G8Component_SetUserData(comp, trap);
                }
                trap->hook_bound = 1;
            }
        }
        if (G8Hazard_IsMovingActive(trap)) {
            trap->owner_tag &= ~1;
            if (trap->col_handle != -1) {
                xz_pair[0] = trap->pos.x;
                xz_pair[1] = trap->pos.z;
                G8Bounds_BuildFromXZ(trap->bounds_buf, xz_pair, trap->bounds_radius);
                G8ColWorld_UpdateShape(G8ColWorld_GetInstance(), trap->col_handle, 0, trap->bounds_buf);
                G8HazardEvent_Init(&evt_desc);
                evt_desc.words[0] = trap->shape_id;
                evt_desc.words[1] = trap->col_handle;
                evt_desc.words[2] = trap->pos.y;
                evt_desc.words[3] = trap->range_val;
                evt_desc.words[4] = trap->owner_tag;
                evt_desc.words[5] = 3;
                evt_desc.words[6] = 6;
                G8HazardEvent_Submit(&evt_desc);
            }
            vec3_set(&next_pos, trap->pos.x,
                     trap->pos.y - ((trap->move_angle - 16384) >> 4), trap->pos.z);
            trap->pos = next_pos;
        }
    }
    return base_status;
}
