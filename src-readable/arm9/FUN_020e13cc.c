// FUN_020e13cc - readable. matched: src/arm9/FUN_020e13cc.c
/* Close all GT2 connections, or cancel active matchmaking if no peers exist yet. */
#include "psz_upper_v6.h"

s32 DwcMain_CloseAllConnections(void)
{
    if (g_DwcMainWork == 0 || Upper6_DwcError_HasError()
        || (g_DwcMainWork->state != DWC_STATE_MATCHING && g_DwcMainWork->state != DWC_STATE_CONNECTED))
        return -1;
    if (g_DwcMainWork->match_closing_flag == 0) {
        DwcFriend_SetGpStatus(DWC_FRIEND_GP_STATUS_ONLINE, &g_DwcOnlineStatusStr, 0);
        Upper6_DwcMatch_RequestClose();
        Upper6_DwcMain_SetState(DWC_STATE_READY);
        return 1;
    }
    g_DwcMainWork->closing_all = 1;
    Upper6_Gt2_CloseAllConnections(g_DwcMainWork->gt2_socket);
    g_DwcMainWork->closing_all = 0;
    return 0;
}
