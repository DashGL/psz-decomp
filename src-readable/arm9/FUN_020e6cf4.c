// FUN_020e6cf4 - readable. matched: src/arm9/FUN_020e6cf4.c
/* Scan the randomized friend list for an eligible host peer and send a reservation command. */
#include "psz_arm9_final_d.h"

int FdDwcMatch_FindNextFriend(int delay_flag, int include_current, int preferred_pid)
{
    FdDwcGpBuddyStatus buddy_status;
    char match_type_buf[12], max_entry_buf[4];
    int buddy_idx;
    char num_entry_buf[4];
    int start, advance, looped, peer_pid, i;

    if (include_current)
        start = FdDwcMatch_GetCnt()->syn_ack_flag;
    else {
        if (FdDwcMatch_GetCnt()->syn_ack_flag < FdDwcMatch_GetCnt()->field344 - 1)
            start = FdDwcMatch_GetCnt()->syn_ack_flag + 1;
        else
            start = 0;
    }

    looped = 0;
    advance = !include_current;
    for (;;) {
        if (advance || looped) {
            FdDwcMatch_GetCnt()->syn_ack_flag++;
            if (FdDwcMatch_GetCnt()->syn_ack_flag >= FdDwcMatch_GetCnt()->field344)
                FdDwcMatch_GetCnt()->syn_ack_flag = 0;
        }
        if (looped && start == FdDwcMatch_GetCnt()->syn_ack_flag) {
            FdDwcMatch_GetCnt()->resv_delay_ms = 3000;
            FdDwcMatch_GetCnt()->resv_delay_tick = FdOs_GetTick();
            FdDwcMatch_GetCnt()->resv_wait_flag = 0;
            return 0;
        }
        looped = 1;
        peer_pid = FdDwcAcc_GetFriendProfileId(FdDwcLogin_GetUserData(),
            FD_MATCH_FRIEND_KEY(FdDwcMatch_GetCnt(), FdDwcMatch_GetCnt()->keys_buf[FdDwcMatch_GetCnt()->syn_ack_flag]));
        if (!peer_pid || peer_pid == -1)
            continue;
        if (!FdDwcAcc_IsValidAuth(FD_MATCH_FRIEND_KEY(FdDwcMatch_GetCnt(), FdDwcMatch_GetCnt()->keys_buf[FdDwcMatch_GetCnt()->syn_ack_flag])))
            continue;
        for (i = 1; i <= FdDwcMatch_GetCnt()->connected_count; i++) {
            if (peer_pid == FdDwcMatch_GetCnt()->peer_profile_ids[i])
                break;
        }
        if (i <= FdDwcMatch_GetCnt()->connected_count)
            continue;
        if (FdGp_GetBuddyIndex(FdDwcMatch_GetCnt()->gp_conn, peer_pid, &buddy_idx) |
            FdGp_GetBuddyStatus(FdDwcMatch_GetCnt()->gp_conn, buddy_idx, &buddy_status))
            continue;
        if (buddy_status.status != 4)
            continue;
        {
            int has_type = FdDwcMain_ExtractKeyVal(FdDwcMatch_KeyMatchTypeDat, match_type_buf, buddy_status.location_str, '/');
            int has_max = FdDwcMain_ExtractKeyVal(FdDwcMatch_KeyMaxEntryDat, max_entry_buf, buddy_status.location_str, '/');
            int has_num = FdDwcMain_ExtractKeyVal(FdDwcMatch_KeyNumEntryDat, num_entry_buf, buddy_status.location_str, '/');
            if (has_type <= 0 || has_max <= 0 || has_num <= 0)
                continue;
        }
        if (FdCrt_StrToUL(match_type_buf, 0, 10) != 3)
            continue;
        if (FdCrt_StrToUL(max_entry_buf, 0, 10) != FdDwcMatch_GetCnt()->peer_limit)
            continue;
        if (peer_pid == preferred_pid)
            delay_flag = 1;
        return FdDwcMatch_SendResvCmd(peer_pid, delay_flag);
    }
}
