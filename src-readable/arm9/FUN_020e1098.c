// FUN_020e1098 - readable. matched: src/arm9/FUN_020e1098.c
/* Copy the player's UTF-16 screen name, verify Wi-Fi connectivity, and kick off asynchronous GameSpy login. */
#include "psz_upper_v9.h"

s32 Dwc_LoginAsync(const u16 *screen_name, s32 unused_flags, void *login_cb, void *login_arg)
{
    u32 name_len;
    if (!screen_name)
        return 0;
    if (Dwc_IsError() || g_DwcMainCtrl->state)
        return 0;
    g_DwcMainCtrl->login_cb = login_cb;
    g_DwcMainCtrl->login_cb_arg = login_arg;
    if (!screen_name || !*screen_name)
        name_len = 0;
    else {
        Upper9_CpuFill16(0, g_DwcMainCtrl->ingamesn, DWC_INGAMESN_BUF_BYTES);
        if (Dwc_StrLen16(screen_name) <= DWC_INGAMESN_MAX_CHARS)
            name_len = Dwc_StrLen16(screen_name);
        else
            name_len = DWC_INGAMESN_MAX_CHARS;
        MI_CpuCopy16(screen_name, g_DwcMainCtrl->ingamesn, name_len << 1);
    }
    g_DwcMainCtrl->ingamesn[name_len] = 0;
    if (DwcInet_GetStatus() != DWC_INET_STATE_CONNECTED) {
        DwcLogin_SetError(2, DWC_LOGIN_ERR_INET_NOT_READY);
        return 1;
    }
    Dwc_SetMainState(1);
    Gs_AvailCheckStart(g_DwcMainCtrl->game_id);
    return 1;
}
