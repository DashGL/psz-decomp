// FUN_020bc0bc - readable. matched: src/arm9/FUN_020bc0bc.c
/* Initialize DS touch panel calibration, start auto-sampling, and reset input state. */
#include <psz_engine_v4.h>

void TouchInput_InitAndCalibrate(void)
{
    u8 calib_buf[8];

    TP_GetUserInfo(calib_buf);
    TP_Init();
    TP_SetCalibrateParam(calib_buf);
    do {
        TP_RequestAutoSamplingStart(TOUCH_CALIB_CMD_A, TOUCH_CALIB_PARAM_A);
        TP_WaitBusy(TOUCH_CALIB_WAIT_A);
    } while (TP_CheckError(TOUCH_CALIB_WAIT_A));
    do {
        TP_RequestSamplingAsync(0, 4, &g_TouchCalibParam, TOUCH_CALIB_TRIES);
        TP_WaitBusy(TOUCH_CALIB_WAIT_B);
    } while (TP_CheckError(TOUCH_CALIB_WAIT_B));
    TouchInput_ResetState();
}
