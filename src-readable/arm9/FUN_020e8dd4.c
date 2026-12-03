// FUN_020e8dd4 - readable. matched: src/arm9/FUN_020e8dd4.c
/* Filter duplicate or rejected servers, assign evaluation scores, and sort the server list. */
#include "psz_arm9_final_d.h"

int FdDwcMatch_SortServerList(int do_sort)
{
    int any_rejected = 0;
    int idx, score, peer_idx, server_pid, removed;
    void *srv;

    for (idx = 0; idx < FdSb_GetServerCount(FdDwcMatch_GetCnt()->sb_handle); idx++) {
        srv = FdSb_GetServer(FdDwcMatch_GetCnt()->sb_handle, idx);
        if (!FdDwcMatch_GetCnt()->match_type) {
            server_pid = FdSb_ServerGetIntValue(srv, FdDwcMatch_KeyPidDat, 0);
            removed = 0;
            for (peer_idx = 1; peer_idx <= FdDwcMatch_GetCnt()->connected_count; peer_idx++) {
                if (server_pid == FdDwcMatch_GetCnt()->peer_profile_ids[peer_idx]) {
                    FdSb_RemoveServer(FdDwcMatch_GetCnt()->sb_handle, srv);
                    idx--;
                    removed = 1;
                    break;
                }
            }
            if (removed)
                continue;
        }
        if (FdDwcMatch_GetCnt()->new_client_cb) {
            FdDwcMatchCnt *s0 = FdDwcMatch_GetCnt();
            FdDwcMatchCnt *s1 = FdDwcMatch_GetCnt();
            score = FD_CALL_NEW_CLIENT_CB(s0, idx, s1->new_client_cb_param);
            if (score > 0) {
                if (score > FD_EVAL_SCORE_MAX)
                    score = FD_EVAL_SCORE_MAX;
                FdSb_ServerAddIntKey(srv, FdDwcMatch_KeyEvalScoreDat, (score << 8) | FdDwcUtil_Rand(256));
            } else {
                FdSb_RemoveServer(FdDwcMatch_GetCnt()->sb_handle, srv);
                idx--;
                any_rejected = 1;
            }
        } else
            FdSb_ServerAddIntKey(srv, FdDwcMatch_KeyEvalScoreDat, FdDwcUtil_Rand(128));
    }
    if (do_sort && FdSb_GetServerCount(FdDwcMatch_GetCnt()->sb_handle))
        FdSb_SortServers(FdDwcMatch_GetCnt()->sb_handle, 0, FdDwcMatch_KeyEvalScoreDat, 0);
    if (any_rejected && !FdSb_GetServerCount(FdDwcMatch_GetCnt()->sb_handle))
        return 0;
    return 1;
}
