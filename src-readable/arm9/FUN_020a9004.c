// FUN_020a9004 - readable. matched: src/arm9/FUN_020a9004.c
/* Clear spawn timer counters, compute next trigger frames, and enable all standard slots. */
#include <psz_ui_v2.h>

void SpawnTimerMgr_ResetAll(SpawnTimerMgr *timer_mgr)
{
    s32 slot_idx;

    if (g_SpawnTimerGlobalState[1])
        g_SpawnTimerGlobalState[1] = 0;
    timer_mgr->elapsed_a = 0;
    timer_mgr->elapsed_b = 0;
    timer_mgr->elapsed_c = 0;
    timer_mgr->next_trigger_frames = timer_mgr->interval_units * SPAWN_TIMER_UNIT_SCALE;
    timer_mgr->state_a = 0;
    timer_mgr->state_b = 0;
    for (slot_idx = 0; slot_idx < SPAWN_TIMER_SLOT_TOTAL; slot_idx++) {
        if (slot_idx != SPAWN_TIMER_SPECIAL_SLOT)
            timer_mgr->slot_enabled[slot_idx] = 1;
    }
}
