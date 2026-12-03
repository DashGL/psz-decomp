// FUN_020e4a2c - readable. matched: src/arm9/FUN_020e4a2c.c
/* Close matchmaking connections, record error, invoke match callback, and clean up. */
#include "psz_upper_v6.h"

void DwcMatch_HandleError(u32 err_type, s32 err_code)
{
    if (Upper6_DwcMatch_GetCtrl() && err_type) {
        Upper6_DwcMatch_CloseAllConns();
        Upper6_DwcError_Set(err_type, err_code);
        DwcFriend_SetGpStatus(DWC_FRIEND_GP_STATUS_ONLINE, g_DwcMatchStatusIdle, 0);
        {
            s32 is_host = UPPER6_BOOL_SELECT(Upper6_DwcMatch_GetCtrl()->match_type == DWC_MATCH_TYPE_FRIENDS_HOST);
            s32 is_self = UPPER6_BOOL_SELECT(Upper6_DwcMatch_GetCtrl()->new_client_pid == 0);
            Upper6_DwcMatch_GetCtrl()->match_cb(
                err_type,
                0,
                is_self,
                is_host,
                DwcFriend_FindByProfileId(Upper6_DwcMatch_GetCtrl()->new_client_pid),
                Upper6_DwcMatch_GetCtrl()->match_cb_param);
        }
        DwcMatch_CleanupSession();
    }
}
