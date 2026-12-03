// FUN_0207a864 - readable. matched: src/arm9/FUN_0207a864.c
/* Tick an active emitter hazard trap, update its collision shape, check hit termination, and spawn periodic effects. */
#include "psz_game_v8.h"

int HazardTrap_TickEmitter(G8HazardTrapExt *trap)
{
    G8FullEffectDesc fx_desc;
    G8HazardEventDesc evt_desc;
    s32 xz_pair[2];
    int base_status = G8Hazard_BaseTick(trap);
    if (!base_status) {
        if (G8Hazard_IsActive(trap)) {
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
                evt_desc.words[6] = 2;
                evt_desc.words[7] = 1;
                if (G8HazardEvent_Submit(&evt_desc) && (trap->owner_tag & 2048))
                    return 1;
            }
            trap->tick_counter++;
            if (trap->tick_counter > trap->emit_period) {
                G8EffectInitBuf_Reset(&fx_desc);
                fx_desc.pos = trap->pos;
                fx_desc.effect_kind = 31;
                fx_desc.owner_id = trap->shape_id;
                G8Effect_SpawnFromInitBuf(&fx_desc, trap->radius_tier, 0);
                trap->tick_counter = 0;
            }
        }
    }
    return base_status;
}
