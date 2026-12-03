// FUN_020e2648 - readable. matched: src/arm9/FUN_020e2648.c
/* Delete a GP buddy if currently logged in and zero out the friend data record. */
#include "psz_upper_v6.h"

void DwcFriend_DeleteFriendData(void *friend_data)
{
    s32 profile_id;
    if (g_DwcFriendGlobals.ctrl && Upper6_DwcLogin_IsLoggedIn() && Upper6_DwcLogin_GetUserData()) {
        profile_id = Upper6_DwcAcc_GetFriendPid(Upper6_DwcLogin_GetUserData(), friend_data);
        if (profile_id && profile_id != -1
            && Upper6_Gp_IsBuddy(g_DwcFriendGlobals.ctrl->gp_conn, profile_id))
            Upper6_Gp_DeleteBuddy(g_DwcFriendGlobals.ctrl->gp_conn, profile_id);
    }
    MI_CpuFill8(friend_data, 0, DWC_FRIEND_RECORD_BYTES);
}
