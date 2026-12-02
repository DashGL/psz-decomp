// FUN_02087d50 - readable. matched: src/arm9/FUN_02087d50.c
/* Update a boss marker scale phase, sinusoidal pulse amplitude, and 2D chase toward its target. */
#include <psz_game_v6.h>

void BossMarker_Update(G6BossMarkerCtrl *marker)
{
    s32 trig_idx;
    s32 delta_x;
    s32 delta_y;

    switch (marker->phase) {
    case 0:
        marker->scale_fx += marker->scale_step;
        --marker->state_timer;
        if (marker->state_timer <= 0) {
            marker->scale_fx = G6_BOSS_MARKER_PEAK_SCALE;
            marker->state_timer = G6_BOSS_MARKER_HOLD_FRAMES;
            marker->phase = 1;
        }
        break;
    case 1:
        --marker->state_timer;
        if (marker->state_timer <= 0) {
            marker->state_timer = marker->fade_duration;
            marker->phase = 2;
        }
        break;
    case 2:
        marker->scale_fx -= marker->scale_step;
        if (marker->scale_fx < 0)
            marker->scale_fx = 0;
        break;
    }
    marker->pulse_angle += marker->pulse_speed;
    trig_idx = G6_TRIG_PAIR(marker->pulse_angle);
    marker->pulse_val = G6_FX32_MUL(marker->pulse_amp, g_SinCosTable[trig_idx]);
    if (marker->pulse_val < 0)
        marker->pulse_val = -marker->pulse_val;
    BossMarker_RefreshVisual(marker);
    delta_x = marker->target_x - marker->cur_x;
    delta_y = marker->target_y - marker->cur_y;
    {
        s32 dist_sq = G6_FX32_MUL(delta_x, delta_x) + G6_FX32_MUL(delta_y, delta_y);
        if (dist_sq / 3 < g_BossMarkerSnapDist)
            VecFx32_CopyTo(&marker->cur_x, &marker->target_x);
        else {
            if (delta_y) {
                trig_idx = G6_TRIG_PAIR_S32(Gx_Atan2Idx(delta_y, delta_x));
                delta_x = G6_FX32_MUL(g_SinCosTable[trig_idx + 1], G6_BOSS_MARKER_STEP_SPEED);
                delta_y = G6_FX32_MUL(g_SinCosTable[trig_idx], G6_BOSS_MARKER_STEP_SPEED);
            } else if (delta_x >= 0)
                delta_x = G6_BOSS_MARKER_STEP_SPEED;
            else
                delta_x = -G6_BOSS_MARKER_STEP_SPEED;
            marker->cur_x += delta_x;
            marker->cur_y += delta_y;
        }
    }
}
