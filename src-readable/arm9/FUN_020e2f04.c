// FUN_020e2f04 - readable. matched: src/arm9/FUN_020e2f04.c
/* Send a GameSpy GP buddy request with an empty reason string and process the result. */
#include "psz_upper_v4.h"

s32 DwcFriend_SendBuddyRequest(s32 profile_id)
{
    s32 gp_result = Upper4_GpSendBuddyRequest(g_DwcFriendGlobalsAlt.ctrl->gp_conn, profile_id, g_DwcEmptyString);
    Upper4_DwcFriend_HandleGpRes(gp_result);
    return gp_result;
}
