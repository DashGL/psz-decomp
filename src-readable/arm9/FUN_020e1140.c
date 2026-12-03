// FUN_020e1140 - readable. matched: src/arm9/FUN_020e1140.c
/* Start friend-list synchronization when logged in and not already updating. */
#include "psz_upper_v6.h"

s32 DwcMain_StartFriendUpdate(s32 unused_flag, s32 update_cb, s32 update_param, s32 status_cb, s32 status_param, s32 delete_cb, s32 delete_param)
{
    if (Upper6_DwcError_HasError() || g_DwcMainWork->state < DWC_STATE_READY
        || g_DwcMainWork->state == DWC_STATE_UPDATE_SERVERS)
        return 0;
    g_DwcMainWork->friend_update_cb = update_cb;
    g_DwcMainWork->friend_update_param = update_param;
    Upper6_DwcMain_SetState(DWC_STATE_UPDATE_SERVERS);
    DwcFriend_StartUpdate(
        UPPER6_PTR_TO_U32(g_DwcMainWork->friend_work_a),
        UPPER6_PTR_TO_U32(g_DwcMainWork->friend_work_b),
        UPPER6_PTR_TO_U32(Upper6_DwcMain_FriendUpdateCb),
        0,
        status_cb,
        status_param,
        delete_cb,
        delete_param);
    return 1;
}
