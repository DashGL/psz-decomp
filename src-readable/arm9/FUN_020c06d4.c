// FUN_020c06d4 - readable. matched: src/arm9/FUN_020c06d4.c
/* Construct the FriendManager singleton, bind its vtable, and validate DWC user data. */
#include <psz_engine_v3.h>

FriendManager *FriendMgr_Ctor(FriendManager *mgr)
{
    mgr->vtbl = g_FriendMgrVtbl;
    mgr->sync_status = FRIEND_SYNC_STATUS_OK;
    mgr->dirty_flag = 0;
    g_FriendState.instance = mgr;
    FriendMgr_RefreshRtcDate();
    mgr->sync_status = FriendMgr_ValidateUserData(mgr);
    return mgr;
}
