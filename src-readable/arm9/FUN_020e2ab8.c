// FUN_020e2ab8 - readable. matched: src/arm9/FUN_020e2ab8.c
/* Update GP presence status, defaulting omitted fields to current GP values. */
#include "psz_upper_v6.h"

s32 DwcFriend_SetGpStatus(s32 gp_status, const void *status_str, const void *loc_str)
{
    if (g_DwcFriendGlobals.ctrl == 0 || Upper6_DwcLogin_IsLoggedIn() == 0)
        return 0;
    if (gp_status == -1)
        gp_status = (*g_DwcFriendGlobals.ctrl->gp_conn)->status;
    if (status_str == 0)
        status_str = (*g_DwcFriendGlobals.ctrl->gp_conn)->status_string;
    if (loc_str == 0)
        loc_str = (*g_DwcFriendGlobals.ctrl->gp_conn)->location_string;
    return Upper6_Gp_SetStatus(g_DwcFriendGlobals.ctrl->gp_conn, gp_status, status_str, loc_str);
}
