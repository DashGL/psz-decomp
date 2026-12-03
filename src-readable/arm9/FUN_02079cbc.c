// FUN_02079cbc - readable. matched: src/arm9/FUN_02079cbc.c
/* Evaluate gate gimmick readiness condition 0..5 against stage flags, lock handles, cooldowns, and global events. */
#include "psz_game_v8.h"

int GateGimmick_QueryCondition(G8GateGimmick *gate, int query_id)
{
    if (query_id == 0) {
        if (gate->meta->gate_kind == 2 && !G8StageFlag_Check(1))
            return 0;
        if (gate->lock_handle)
            return G8LockHandle_IsOpen(gate->lock_handle);
        return 1;
    } else if (query_id == 1) {
        if (gate->meta->gate_kind == 0)
            return G8Gate_IsUnlocked(gate);
        return 1;
    } else if (query_id == 2) {
        if (G8_SELECT_NZ(*gate->status_byte_ptr & 0x80))
            return 1;
        return 0;
    } else if (query_id == 3) {
        if (!gate->cooldown)
            return 1;
        return 0;
    } else if (query_id == 4) {
        if (G8Gate_IsInteractable(gate) && G8QuestCond_Check(2))
            return 1;
        return 0;
    } else if (query_id == 5) {
        if ((gate->flags & 4) && G8GlobalEventMgr_Get()->current_event_id != 0x0e &&
            G8GlobalEventMgr_Test(G8GlobalEventMgr_Get(), 0x0e, 1))
            return 0;
        if (G8Gate_IsInteractable(gate))
            return 1;
        return 0;
    }
    return 0;
}
