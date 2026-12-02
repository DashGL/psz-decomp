// FUN_020c0b64 - readable. matched: src/arm9/FUN_020c0b64.c
/* Validate global DWC user data and update the manager dirty flag and sync status code. */
#include <psz_engine_v3.h>

u32 FriendMgr_ValidateUserData(FriendManager *mgr)
{
    const void *user_data = g_FriendDwcUserData;

    if (!DWC_CheckDirtyFlag(user_data)) {
        if (DWC_CheckUserData(user_data) == 1 && DWC_CheckHasProfile(user_data) == 1)
            mgr->dirty_flag = 0;
        else
            mgr->dirty_flag = 1;
        return FRIEND_SYNC_STATUS_INIT;
    }
    if (DWC_CheckUserData(user_data) == 1) {
        if (DWC_CheckHasProfile(user_data) == 1) {
            mgr->dirty_flag = 0;
            return FRIEND_SYNC_STATUS_OK;
        }
        mgr->dirty_flag = 1;
        return FRIEND_SYNC_STATUS_DIRTY;
    }
    mgr->dirty_flag = 1;
    return FRIEND_SYNC_STATUS_DIRTY;
}
