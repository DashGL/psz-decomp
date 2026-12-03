// FUN_020e7960 - readable. matched: src/arm9/FUN_020e7960.c
/* Transition GP status to online, clean up matchmaking, and invoke completion callback. */
#include "psz_upper_v6.h"

void DwcMatch_CompleteMatch(void)
{
    if (DwcMatch_HandleGpResult(DwcFriend_SetGpStatus(DWC_FRIEND_GP_STATUS_ONLINE, g_DwcMatchStatusIdle, 0)) == 0) {
        s32 is_host;
        s32 is_self;
        DwcMatch_CleanupSession();
        is_host = UPPER6_SELECT(
            Upper6_DwcMatch_GetCtrl()->new_client_pid != 0,
            1,
            Upper6_DwcMatch_GetCtrl()->match_type == DWC_MATCH_TYPE_FRIENDS_HOST);
        is_self = Upper6_DwcMatch_GetCtrl()->new_client_pid == 0;
        Upper6_DwcMatch_GetCtrl()->match_cb(
            0,
            1,
            is_self,
            is_host,
            DwcFriend_FindByProfileId(Upper6_DwcMatch_GetCtrl()->new_client_pid),
            Upper6_DwcMatch_GetCtrl()->match_cb_param);
        Upper6_DwcMatch_GetCtrl()->suspend_flag = 0;
    }
}
