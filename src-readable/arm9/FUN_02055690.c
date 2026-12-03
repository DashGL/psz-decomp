// FUN_02055690 - readable. matched: src/arm9/FUN_02055690.c
/* Update the beacon user game info payload (up to 112 bytes), GGID, TGID, and attribute byte. */
#include "psz_nitro_arm_v5.h"

s32 WM_SetGameInfo(void *callback, const void *user_game_info, u32 length, u32 ggid, u16 tgid, u8 attr)
{
    s32 err_code = WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_MP_PARENT);
    if (err_code)
        return err_code;
    if (!user_game_info)
        return WM_ERRCODE_INVALID_PARAM;
    if (length > WM_GAMEINFO_MAX_BYTES)
        return WM_ERRCODE_INVALID_PARAM;
    MI_CpuCopy16(user_game_info, g_WmUserGameInfoBuf, length);
    DC_StoreRange(g_WmUserGameInfoBuf, length);
    WMi_SetCallbackTable(WM_APIID_SET_GAMEINFO, callback);
    err_code = WMi_SendCommand(WM_APIID_SET_GAMEINFO, 5, g_WmUserGameInfoBuf, length, ggid, tgid, attr);
    if (!err_code)
        err_code = WM_ERRCODE_OPERATING;
    return err_code;
}
