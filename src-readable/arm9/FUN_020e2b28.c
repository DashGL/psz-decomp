// FUN_020e2b28 - readable. matched: src/arm9/FUN_020e2b28.c
/* Notify buddy-list change and status callbacks for the specified friend index. */
#include "psz_upper_v6.h"

void DwcFriend_NotifyBuddyChanged(s32 friend_idx)
{
    DwcGpBuddyStatus buddy_status;
    DwcFriendWork *friend_ctrl = g_DwcFriendGlobalsAlt.ctrl;
    if (friend_ctrl->buddy_cb && friend_ctrl->state != 1)
        friend_ctrl->buddy_cb(friend_idx, friend_ctrl->buddy_param);
    if (g_DwcFriendGlobalsAlt.ctrl->status_cb) {
        s32 status_val = Upper6_DwcFriend_GetStatusStr(
            &g_DwcFriendGlobalsAlt.ctrl->friend_list[friend_idx],
            buddy_status.location_string);
        g_DwcFriendGlobalsAlt.ctrl->status_cb(
            friend_idx,
            status_val,
            buddy_status.location_string,
            g_DwcFriendGlobalsAlt.ctrl->status_param);
    }
}
