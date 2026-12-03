// FUN_020557f8 - readable. matched: src/arm9/FUN_020557f8.c
/* Configure Wireless Manager CAM, frame, and MP lifetime timeout thresholds from IDLE state. */
#include "psz_nitro_arm_v5.h"

s32 WM_SetLifeTime(void *callback, u16 table_num, u16 cam_life, u16 frame_life, u16 mp_life)
{
    u16 cmd_words[5];
    WM_GetSystemWork();
    s32 err_code = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (err_code)
        return err_code;
    WMi_SetCallbackTable(WM_APIID_SET_LIFETIME, callback);
    cmd_words[0] = WM_APIID_SET_LIFETIME;
    cmd_words[1] = table_num;
    cmd_words[2] = cam_life;
    cmd_words[3] = frame_life;
    cmd_words[4] = mp_life;
    err_code = WMi_SendCommandDirect(cmd_words, sizeof(cmd_words));
    if (!err_code)
        err_code = WM_ERRCODE_OPERATING;
    return err_code;
}
