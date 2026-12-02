// FUN_020bd670 - readable. matched: src/arm9/FUN_020bd670.c
/* Handle DWC login completion: bind server/recv callbacks on success or flag login error. */
#include <psz_engine_v4.h>

void DwcSession_OnLoginComplete(DwcSession *session, s32 err, s32 profile_id)
{
    if (!err) {
        session->profile_id = profile_id;
        DwcSession_ResetFriendStatuses(session);
        DWC_UpdateServersAsync(
            0, DwcSession_OnFriendsUpdated,
            0, DwcSession_OnFriendStatusThunk,
            0, DwcSession_OnBuddyDeletedThunk, 0);
        DWC_SetConnectionClosedCallback(DwcSession_OnConnClosedThunk, 0);
        DWC_SetUserRecvCallback(DwcSession_OnUserRecvThunk);
        session->state = DWC_STATE_LOGGED_IN;
    } else
        session->error_code = DWC_ERR_LOGIN_FAILED;
}
