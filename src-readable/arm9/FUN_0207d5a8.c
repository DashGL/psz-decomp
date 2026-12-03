// FUN_0207d5a8 - readable. matched: src/arm9/FUN_0207d5a8.c
/* Tick an active field hazard trap, update its collision bounds, submit its event descriptor, and flush every 8 ticks. */
#include "psz_game_v8.h"

int HazardTrap_Tick(G8HazardTrapObj *trap)
{
    int base_status = G8Hazard_BaseTick(trap);
    G8HazardEventDesc evt_desc;
    s32 session_state[5];
    s32 xz_pair[2];
    if (!base_status && G8Hazard_IsActive(trap)) {
        if (trap->col_handle != -1) {
            xz_pair[0] = trap->pos_x;
            xz_pair[1] = trap->pos_z;
            G8Bounds_BuildFromXZ(trap->bounds_buf, xz_pair, trap->bounds_radius);
            G8ColWorld_UpdateShape(G8ColWorld_GetInstance(), trap->col_handle, 0, trap->bounds_buf);
            G8HazardEvent_Init(&evt_desc);
            evt_desc.words[0] = trap->shape_id;
            evt_desc.words[1] = trap->col_handle;
            evt_desc.words[2] = trap->pos_y;
            evt_desc.words[3] = trap->range_val;
            evt_desc.words[4] = trap->owner_tag;
            evt_desc.words[5] = G8_HAZARD_EVENT_KIND;
            evt_desc.words[6] = G8_HAZARD_EVENT_SUB;
            G8HazardEvent_Submit(&evt_desc);
        }
        session_state[0] = g_G8ActiveSessionPtr->state_words[0];
        session_state[1] = g_G8ActiveSessionPtr->state_words[1];
        session_state[2] = g_G8ActiveSessionPtr->state_words[2];
        session_state[3] = g_G8ActiveSessionPtr->state_words[3];
        session_state[4] = g_G8ActiveSessionPtr->state_words[4];
        if (!G8SessionState_IsPaused(session_state))
            G8Hazard_SyncEffect(trap);
        trap->tick_counter++;
        if (trap->tick_counter > G8_HAZARD_RESET_TICKS) {
            trap->tick_counter = 0;
            G8Hazard_FlushPeriodic();
        }
    }
    return base_status;
}
