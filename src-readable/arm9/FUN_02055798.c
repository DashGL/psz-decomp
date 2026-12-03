// FUN_02055798 - readable. matched: src/arm9/FUN_02055798.c
/* Set Wireless Manager CAM, frame, and MP timeout lifetimes via ARM7 command 29. */
#include "psz_nitro_arm_v3.h"

s32 WM_SetLifeTime(void *callback, u32 table_no, u32 cam_life, u32 frame_life, u16 mp_life)
{
    s32 err_code = WMi_CheckIdle();
    if (err_code)
        return err_code;
    WMi_SetCallbackTable(WM_APIID_SET_LIFETIME, callback);
    err_code = WMi_SendCommand(WM_APIID_SET_LIFETIME, 4, table_no, cam_life, frame_life, N3_U32(mp_life));
    return err_code ? err_code : WM_ERRCODE_OPERATING;
}
