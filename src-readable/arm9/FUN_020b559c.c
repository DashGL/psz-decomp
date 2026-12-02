// FUN_020b559c - readable. matched: src/arm9/FUN_020b559c.c
/* Schedule paired burst-wave callbacks across all eight table delays scaled by rate. */
#include <psz_engine_v2.h>

void EventSeq_ScheduleBurstWaves(s32 ctx, s32 owner_id, s32 rate)
{
    BurstWaveTable delays_tbl = g_BurstWaveDelays;
    s32 wave_idx;

    for (wave_idx = 0; wave_idx < BURST_WAVE_COUNT; wave_idx++) {
        s32 scaled_delay = (delays_tbl.delays[wave_idx] << FX32_SHIFT) / rate;
        EventTimer_Schedule(scaled_delay, EventSeq_BurstWaveCb, owner_id, 0);
        EventTimer_Schedule(scaled_delay, EventSeq_BurstWaveCb, owner_id, 1);
    }
}
