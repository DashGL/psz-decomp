// FUN_0206aa10 - readable. matched: src/arm9/FUN_0206aa10.c
/* Read factory touch-screen calibration points from NVRAM user info and compute TPCalibrateParam. */
#include "psz_nitro_arm_v5.h"

s32 TP_GetUserInfo(TPCalibrateParam *calib_out)
{
    const OSUserInfoNvram *nvram = N5_HW_USER_INFO_NVRAM;
    u16 raw_x1 = nvram->tp_raw_x1;
    u16 raw_y1 = nvram->tp_raw_y1;
    u16 raw_x2 = nvram->tp_raw_x2;
    u16 raw_y2 = nvram->tp_raw_y2;
    u8 dx1 = nvram->tp_dx1;
    u8 dy1 = nvram->tp_dy1;
    u8 dx2 = nvram->tp_dx2;
    u8 dy2 = nvram->tp_dy2;
    if ((raw_x1 == 0 && raw_x2 == 0 && raw_y1 == 0 && raw_y2 == 0)
        || TP_CalcCalibrateParam(calib_out, raw_x1, raw_y1, dx1, dy1, raw_x2, raw_y2, dx2, dy2)) {
        calib_out->x0 = 0;
        calib_out->y0 = 0;
        calib_out->x_dot_size = 0;
        calib_out->y_dot_size = 0;
        return 1;
    }
    return 1;
}
