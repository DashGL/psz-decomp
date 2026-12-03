// FUN_020e316c - readable. matched: src/arm9/FUN_020e316c.c
/* Validate an incoming GP buddy request's profile info against the local friend roster and authorize or deny it. */
#include "psz_arm9_final_d.h"

void FdDwcFriend_OnBuddyRequestInfo(void *gp_conn, FdDwcGpInfoMsg *info)
{
    char gamecode_str[5], key_str[0x14];
    int idx;
    int matched = 0;

    if (info->result)
        return;
    for (idx = 0; idx < FdDwcFriend_GlobalDat.cnt->friend_count; idx++) {
        if (FdDwcAcc_GetFriendType(&FdDwcFriend_GlobalDat.cnt->friend_list[idx]) == 1) {
            FdDwcAcc_FormatFriendKey(FdDwcLogin_GetUserData(), &FdDwcFriend_GlobalDat.cnt->friend_list[idx], key_str);
            if (!FdCrt_StrCmp(key_str, info->lastname)) {
                FdGp_AuthBuddyRequest(gp_conn, info->profile_id);
                FdDwcAcc_SetFriendProfileId(&FdDwcFriend_GlobalDat.cnt->friend_list[idx], info->profile_id);
                FdDwcAcc_SetFriendSync(&FdDwcFriend_GlobalDat.cnt->friend_list[idx], 1);
                matched = 1;
            }
        } else if (FdDwcAcc_GetFriendType(&FdDwcFriend_GlobalDat.cnt->friend_list[idx]) == 3 ||
                   FdDwcAcc_GetFriendType(&FdDwcFriend_GlobalDat.cnt->friend_list[idx]) == 2) {
            u32 gamecode = FdDwcLogin_GetUserData()->gamecode;
            int profile_id;
            OS_SNPrintf(gamecode_str, 5, FdDwcFriend_FmtGameCodeDat,
                        FD_AS_U8(gamecode >> 24),
                        FD_AS_U8(gamecode >> 16),
                        FD_AS_U8(gamecode >> 8),
                        FD_AS_U8(gamecode));
            profile_id = info->profile_id;
            if (profile_id == FdDwcAcc_GetFriendProfileId(FdDwcLogin_GetUserData(), &FdDwcFriend_GlobalDat.cnt->friend_list[idx])) {
                if (!FdCrt_MemCmp(gamecode_str, info->extra, 4)) {
                    FdGp_AuthBuddyRequest(gp_conn, profile_id);
                    FdDwcAcc_SetFriendSync(&FdDwcFriend_GlobalDat.cnt->friend_list[idx], 1);
                    matched = 1;
                }
            }
        }
    }
    if (matched)
        FdDwcFriend_SendBuddyRequest(info->profile_id);
    else
        FdGp_DenyBuddyRequest(gp_conn, info->profile_id);
}
