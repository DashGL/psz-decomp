// FUN_020bd5a4 - readable. matched: src/arm9/FUN_020bd5a4.c
/* Process DWC inet startup and kick off FriendsMatch login once connected without errors. */
#include <psz_engine_v5.h>

void DwcSession_StartLogin(DwcSession *session)
{
    DwcLib_ProcessInet(session);
    if (DwcLib_IsInetConnected() && !DwcLib_GetLastError(0)) {
        s32 profile_handle;

        FriendMgr_GetInstance();
        FriendMgr_GetInstance();
        profile_handle = FriendMgr_GetProfileData();
        DwcLib_InitFriendsMatch(session->dwc_work, profile_handle, DWC_LOGIN_GAME_CODE,
                                g_DwcLoginConfig[0x10], g_DwcLoginConfig[0x11],
                                0, 0, FriendMgr_GetFriendList(), DWC_FRIEND_COUNT);
        DwcLib_SetGameName(0, g_DwcGameName, 8);
        DwcLib_LoginAsync(session->login_name, 0, ENG5_FN_PTR(DwcSession_OnLoginDone), 0);
        session->state = DWC_STATE_LOGIN;
    }
}
