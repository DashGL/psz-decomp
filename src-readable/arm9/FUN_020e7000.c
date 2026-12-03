// FUN_020e7000 - readable. matched: src/arm9/FUN_020e7000.c
/* Abort an in-progress peer connection attempt and advance or roll back matchmaking state. */
#include "psz_arm9_final_d.h"

int FdDwcMatch_CancelPeer(u32 profile_id)
{
    int not_self = (FdDwcMatch_GetCnt()->closed_flag &&
                    FdDwcMatch_GetCnt()->qr2_match_flag == FdDwcMatch_GetCnt()->my_profile_id)
                   ? FD_RESV_SELF_CLOSED : FD_RESV_OTHER_PEER;

    if (not_self) {
        FdDwcMatch_GetCnt()->closed_flag = 0;
        FdDwcMatch_GetCnt()->qr2_match_flag = 0;
        FdQr2_SendStateChanged(FdDwcMatch_GetCnt()->qr2_rec);
    }
    if (FdDwcMatch_GetCnt()->connected_count < 31) {
        FdDwcMatchCnt *c1 = FdDwcMatch_GetCnt();
        FdDwcMatchCnt *c2 = FdDwcMatch_GetCnt();
        c1->peer_profile_ids[c2->connected_count + 1] = 0;
    }
    FdDwcMatch_GetCnt()->cmd_id = 0xff;
    if (FdDwcMatch_GetCnt()->nn_cookie) {
        FdNatNeg_RemoveByCookie(FdDwcMatch_GetCnt()->nn_cookie);
        FdDwcMatch_GetCnt()->nn_cookie = 0;
    }
    {
        FdDwcMatchCnt *c1 = FdDwcMatch_GetCnt();
        FdDwcMatchCnt *c2 = FdDwcMatch_GetCnt();
        c1->cur_peer_slot = c2->connected_count;
    }
    FdDwcMatch_GetCnt()->search_profile_id = 0;
    if (!not_self) {
        if (FdDwcMatch_GetCnt()->match_type != 3)
            FdDwcMatch_CloseAllPeers();
    } else if (!FdDwcMatch_GetCnt()->match_type) {
        FdDwcMatchCnt *cnt;
        FdDwcMatch_SetState(3);
        FdDwcMatch_GetCnt()->sb_update_flag = 2;
        cnt = FdDwcMatch_GetCnt();
        cnt->sb_update_tick = FdOs_GetTick();
    } else if (FdDwcMatch_GetCnt()->match_type == 1) {
        FdDwcMatch_SetState(4);
        FdDwcMatch_FindNextFriend(1, 0, 0);
    } else if (FdDwcMatch_GetCnt()->match_type == 2) {
        int i;
        FdDwcMatch_SetState(14);
        FdDwcMatch_GetCnt()->close_ack_bitmap = 0;
        FdDwcMatch_GetCnt()->field1b2 = 0;
        FdDwcMatch_InitCloseWait(profile_id);
        for (i = 1; i <= FdDwcMatch_GetCnt()->connected_count; i++) {
            if (!FdDwcMatch_SendCloseCmd(FdDwcMatch_GetCnt()->peer_profile_ids[i], 13))
                return 0;
        }
        if (!FdDwcMatch_GetCnt()->connected_count)
            FdDwcMatch_NotifyMatchDone(2);
    }
    return 1;
}
