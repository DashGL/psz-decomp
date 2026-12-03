// FUN_020e32ac - readable. matched: src/arm9/FUN_020e32ac.c
/* Resolve pending friend entries matching a GP profile-search response, deduplicate, and notify updates. */
#include "psz_upper_v9.h"

void DwcFriend_OnProfileSearchReply(void *gp_conn, const DwcGpProfileSearchMsg *reply)
{
    s32 updated = 0;
    s32 already_buddy = 0;
    s32 idx;
    char login_id_buf[24];
    if (reply->result)
        return;
    for (idx = 0; idx < g_DwcFriendGlobalUnk.ctrl->friend_list_len; idx++) {
        if (DwcAcc_GetFriendFlag(&g_DwcFriendGlobalUnk.ctrl->friend_list[idx]) == DWC_FRIEND_FLAG_TEMP) {
            void *user_data = DwcLogin_GetUserData();
            DwcAcc_FormatFriendLoginId(user_data, &g_DwcFriendGlobalUnk.ctrl->friend_list[idx], login_id_buf);
            if (!Upper9_StrCmp(login_id_buf, reply->uniquenick)) {
                DwcAcc_SetFriendProfileId(&g_DwcFriendGlobalUnk.ctrl->friend_list[idx], reply->profile_id);
                DwcAcc_SetBuddyFlag(&g_DwcFriendGlobalUnk.ctrl->friend_list[idx]);
                updated = 1;
            }
        } else if (DwcAcc_GetFriendFlag(&g_DwcFriendGlobalUnk.ctrl->friend_list[idx]) == DWC_FRIEND_FLAG_PROFILE ||
                   DwcAcc_GetFriendFlag(&g_DwcFriendGlobalUnk.ctrl->friend_list[idx]) == DWC_FRIEND_FLAG_KEY) {
            void *user_data = DwcLogin_GetUserData();
            u32 friend_pid = DwcAcc_GetFriendProfileId(user_data, &g_DwcFriendGlobalUnk.ctrl->friend_list[idx]);
            if (reply->profile_id == friend_pid) {
                if (DwcAcc_IsBuddy(&g_DwcFriendGlobalUnk.ctrl->friend_list[idx]) == 1)
                    already_buddy = 1;
                else {
                    DwcAcc_SetFriendProfileId(&g_DwcFriendGlobalUnk.ctrl->friend_list[idx], reply->profile_id);
                    DwcAcc_SetBuddyFlag(&g_DwcFriendGlobalUnk.ctrl->friend_list[idx]);
                    updated = 1;
                }
            }
        }
    }
    if (updated) {
        s32 keep_idx = DwcFriend_DeduplicateList(g_DwcFriendGlobalUnk.ctrl->friend_list,
                                                 g_DwcFriendGlobalUnk.ctrl->friend_list_len,
                                                 reply->profile_id);
        if (!already_buddy) {
            DwcAcc_SetFriendStatus(&g_DwcFriendGlobalUnk.ctrl->friend_list[keep_idx], 1);
            DwcFriend_NotifyStatusChange(keep_idx);
        }
        g_DwcFriendGlobalUnk.ctrl->dirty = 1;
    }
}
