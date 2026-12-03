// FUN_0206b15c - readable. matched: src/arm9/FUN_0206b15c.c
/* Convert raw 12-bit touch-panel coordinates into calibrated, screen-clamped 256x192 pixel coords. */
#include "psz_nitro_arm_v5.h"

void TP_GetCalibratedPoint(TPData *disp, const TPData *raw)
{
    TPCalibrateWork *calib;
    if (!g_TpWork.calibrate_flg) {
        *disp = *raw;
        return;
    }
    calib = &g_TpCalibrate;
    disp->touch = raw->touch;
    disp->validity = raw->validity;
    if (raw->touch == 0) {
        disp->x = 0;
        disp->y = 0;
        return;
    }
    disp->x = N5_U16((N5_S64(calib->x_dot_size_inv) * (N5_S64(raw->x << 2) - calib->x0)) >> 22);
    if (N5_S16(disp->x) < 0)
        disp->x = 0;
    else if (N5_S16(disp->x) > TP_SCREEN_MAX_X)
        disp->x = TP_SCREEN_MAX_X;
    disp->y = N5_U16((N5_S64(calib->y_dot_size_inv) * (N5_S64(raw->y << 2) - calib->y0)) >> 22);
    if (N5_S16(disp->y) < 0)
        disp->y = 0;
    else if (N5_S16(disp->y) > TP_SCREEN_MAX_Y)
        disp->y = TP_SCREEN_MAX_Y;
}
