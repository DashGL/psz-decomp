// FUN_020e2990 - readable. matched: src/arm9/FUN_020e2990.c
/* Request GameSpy GP profile info for a buddy when a friend list is attached. */
#include "psz_upper_v4.h"

void DwcFriend_GetBuddyInfo(void *gp_conn, const s32 *profile_id)
{
    if (g_DwcFriendGlobalsAlt.ctrl->friend_list)
        Upper4_GpGetInfo(gp_conn, *profile_id, 0, 0, Upper4_DwcFriend_InfoCb, 0);
}
