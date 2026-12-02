// FUN_020a96f0 - readable. matched: src/arm9/FUN_020a96f0.c
/* Randomize a spawn timer slot's interval from its descriptor range and scale factor. */
#include <psz_hud_sys.h>

void SpawnTimer_RollInterval(SpawnTimerState *timer_state, const SpawnIntervalDesc *desc, int slot_idx)
{
    if (slot_idx < SPAWN_TIMER_SLOT_COUNT) {
        int min_frames = desc->min_units * SPAWN_TIMER_UNIT_FRAMES;
        int max_frames = desc->max_units * SPAWN_TIMER_UNIT_FRAMES;
        int jitter = StageRng_RandRange(max_frames - min_frames);
        timer_state->intervals[slot_idx] = timer_state->rate_scale * (min_frames + jitter);
        if (timer_state->intervals[slot_idx] <= 0)
            timer_state->elapsed[slot_idx] = 0;
    }
}
