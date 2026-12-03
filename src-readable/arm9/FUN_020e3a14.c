// FUN_020e3a14 - readable. matched: src/arm9/FUN_020e3a14.c
/* Start DWC anybody matchmaking: copy optional filter string, create ServerBrowser, publish status, and launch server search. */
#include "psz_arm9_final_d.h"

void FdDwcMatch_StartAnybodyMatch(int max_peers, const char *filter_str, int eval_cb, int eval_param,
                                  int new_client_cb, int new_client_param)
{
    char filter_buf[0x100];

    if (FdDwcMatch_AuxGlobalDat.filter_str) {
        FdDwcMem_Free(4, FdDwcMatch_AuxGlobalDat.filter_str, 0);
        FdDwcMatch_AuxGlobalDat.filter_str = 0;
    }
    if (filter_str) {
        int base_len = FdDwcMatch_BuildFilter(filter_buf, -1, 0x20, 3);
        int max_len = 0x100 - base_len - FdCrt_StrLen(FdDwcMatch_FilterJoinDat);
        FdDwcMatch_AuxGlobalDat.filter_str = FdDwcMem_Alloc(4, max_len);
        if (!FdDwcMatch_AuxGlobalDat.filter_str) {
            FdDwcMatch_SetError(9, -80001);
            return;
        }
        MI_CpuCopy8(filter_str, FdDwcMatch_AuxGlobalDat.filter_str, max_len);
        *(FdDwcMatch_AuxGlobalDat.filter_str + max_len - 1) = 0;
    }
    FdDwcMatch_SetupParams(0, max_peers, eval_cb, eval_param);
    FdDwcMatch_GetCnt()->new_client_cb = new_client_cb;
    FdDwcMatch_GetCnt()->new_client_cb_param = new_client_param;
    FdDwcMatch_SetState(2);
    if (!FdDwcMatch_GetCnt()->sb_handle) {
        FdDwcMatchCnt *c0 = FdDwcMatch_GetCnt();
        FdDwcMatchCnt *c1 = FdDwcMatch_GetCnt();
        FdDwcMatchCnt *c2 = FdDwcMatch_GetCnt();
        FdDwcMatchCnt *c3 = FdDwcMatch_GetCnt();
        c0->sb_handle = FdSb_New(c1->game_name, c2->game_name, c3->secret_key, 0, 0x14, 1, 0, FdDwcMatch_OnSbCallback, 0);
    }
    if (!FdDwcMatch_GetCnt()->sb_handle && FdDwcMatch_HandleSbErr(5))
        return;
    FdDwcFriend_SetStatusString(3, FdDwcMatch_StatusMatchDat, 0);
    if (!FdDwcMatch_HandleSbErr(FdDwcMatch_UpdateServerList(FdDwcMatch_GetCnt()->my_profile_id))) {
        if (!FdDwcMatch_GetCnt()->qr2_rec)
            FdDwcMatch_InitQr2(FdDwcMatch_GetCnt()->my_profile_id);
        FdDwcMatch_ResetSbRetry(0);
    }
}
