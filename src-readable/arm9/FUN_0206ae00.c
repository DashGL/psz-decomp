// FUN_0206ae00 - readable. matched: src/arm9/FUN_0206ae00.c
/* Scan the touch-panel auto-sampling ring backward to assemble the latest valid X/Y coordinates. */
#include "psz_arm_tail_v1.h"

At1TpSample *TP_GetLatestRawPointInAuto(At1TpSample *out_sample)
{
    int step;
    u32 latest;

    out_sample->validity = TP_VALIDITY_INVALID_XY;
    latest = g_TpWork.latest_index;
    if (g_TpWork.sampling_freq == 1 || g_TpWork.ring_length == 1) {
        *out_sample = g_TpWork.ring_buf[latest];
        return out_sample;
    }
    for (step = 0; step < g_TpWork.sampling_freq && step < g_TpWork.ring_length - 1; ++step) {
        int ring_idx = AT1_INT(latest) - step;
        At1TpSample *sample;
        if (ring_idx < 0)
            ring_idx += g_TpWork.ring_length;
        sample = &g_TpWork.ring_buf[ring_idx];
        if (!sample->touch) {
            *out_sample = *sample;
            return out_sample;
        }
        if ((out_sample->validity & TP_VALIDITY_INVALID_X) && !(sample->validity & TP_VALIDITY_INVALID_X)) {
            out_sample->x = sample->x;
            if (step)
                out_sample->validity &= ~TP_VALIDITY_INVALID_X;
        }
        if ((out_sample->validity & TP_VALIDITY_INVALID_Y) && !(sample->validity & TP_VALIDITY_INVALID_Y)) {
            out_sample->y = sample->y;
            if (step)
                out_sample->validity &= ~TP_VALIDITY_INVALID_Y;
        }
        if (!out_sample->validity) {
            out_sample->touch = 1;
            return out_sample;
        }
    }
    out_sample->touch = 1;
    return out_sample;
}
