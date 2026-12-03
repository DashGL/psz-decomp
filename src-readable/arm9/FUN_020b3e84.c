// FUN_020b3e84 - readable. matched: src/arm9/FUN_020b3e84.c
/* Re-evaluate lock-on targets and position, pulse, or hide the lock-on reticle marker over the winning target. */
#include "psz_game_v8.h"

void LockOnState_UpdateMarker(G8LockOnState *lock_state)
{
    u8 prev_id = lock_state->target_id;
    int eval_idx;
    int find_idx;
    lock_state->target_id = G8_LOCKON_ID_NONE;
    lock_state->best_priority = -1;
    for (eval_idx = 0; eval_idx < g_G8LockOnHeader.count; eval_idx++) {
        if (g_G8LockOnEntries[eval_idx].obj)
            G8LockOnTarget_Evaluate(g_G8LockOnEntries[eval_idx].obj);
    }
    if (lock_state->best_priority != -1) {
        int matched_idx = -1;
        for (find_idx = 0; find_idx < g_G8LockOnHeader.count; find_idx++) {
            if (lock_state->target_id == g_G8LockOnEntries[find_idx].id) {
                matched_idx = find_idx;
                break;
            }
        }
        if (matched_idx >= 0 && matched_idx < g_G8LockOnHeader.count && lock_state->marker) {
            if (g_G8LockOnEntries[matched_idx].obj && g_G8LockOnEntries[matched_idx].obj->body) {
                VecFx32 marker_pos;
                G8LockOnMarker_SetVisible(lock_state->marker, 1);
                marker_pos = g_G8LockOnEntries[matched_idx].obj->body->pos;
                marker_pos.y += G8_LOCKON_Y_OFFSET;
                G8LockOnMarker_SetPos(lock_state->marker, &marker_pos);
                if (prev_id != lock_state->target_id)
                    G8LockOnMarker_TriggerPulse(lock_state->marker);
            }
        }
    } else if (lock_state->marker)
        G8LockOnMarker_SetVisible(lock_state->marker, 0);
}
