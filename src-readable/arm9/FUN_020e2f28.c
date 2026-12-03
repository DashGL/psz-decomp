// FUN_020e2f28 - readable. matched: src/arm9/FUN_020e2f28.c
/* Query GP buddy status for a friend record if logged in and buddy is registered. */
#include "psz_upper_v6.h"

s32 DwcFriend_GetGpBuddyStatus(const void *friend_data, void *out_status)
{
    s32 profile_id;
    s32 buddy_idx = 0;
    void *status_buf = out_status;
    if (g_DwcFriendGlobals.ctrl == 0 || Upper6_DwcLogin_IsLoggedIn() == 0)
        return 0;
    profile_id = Upper6_DwcAcc_GetFriendPid(Upper6_DwcLogin_GetUserData(), friend_data);
    if (profile_id > 0) {
        if (Upper6_Gp_GetBuddyIndex(g_DwcFriendGlobals.ctrl->gp_conn, profile_id, &buddy_idx))
            return 0;
    }
    if (profile_id <= 0 || buddy_idx == -1)
        return 0;
    switch (Upper6_Gp_GetBuddyStatus(g_DwcFriendGlobals.ctrl->gp_conn, buddy_idx, status_buf)) {
    case 0:
        break;
    default:
        return 0;
    }
    return 1;
}
