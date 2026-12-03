// FUN_020e29d8 - readable. matched: src/arm9/FUN_020e29d8.c
/* Dispatch a GP buddy status notification to the registered friend status callback. */
#include "psz_upper_v6.h"

void DwcFriend_OnBuddyStatus(void *gp_conn, const DwcGpBuddyMsgArg *buddy_msg)
{
    DwcGpBuddyStatus buddy_status;
    if (g_DwcFriendGlobalsAlt.ctrl->status_cb) {
        s32 friend_idx = DwcFriend_FindByProfileId(buddy_msg->profile_id);
        if (friend_idx != -1) {
            Upper6_Gp_GetBuddyStatus(gp_conn, buddy_msg->index, &buddy_status);
            g_DwcFriendGlobalsAlt.ctrl->status_cb(
                friend_idx,
                UPPER6_TO_U8(buddy_status.status),
                buddy_status.location_string,
                g_DwcFriendGlobalsAlt.ctrl->status_param);
        }
    }
}
