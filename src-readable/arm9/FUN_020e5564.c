// FUN_020e5564 - readable. matched: src/arm9/FUN_020e5564.c
/* Build the ServerBrowsing key list and SQL filter for the current matchmaking state and trigger a limited server-list update. */
#include "psz_arm9_final_d.h"

int FdDwcMatch_UpdateServerList(int target_pid)
{
    char filter_buf[0x100];
    char key_list[0xa1];
    int key_count, idx, sb_err;

    key_list[0] = 8;
    key_list[1] = 10;
    key_list[2] = 0x32;
    key_list[3] = 0x33;
    key_list[4] = 0x34;
    key_list[5] = 0x35;
    key_list[6] = 0x36;
    key_count = 7;
    if (FdDwcMatch_GetCnt()->match_type == 0 || FdDwcMatch_GetCnt()->match_type == 1) {
        for (idx = 0; idx < 0x9a; idx++) {
            if (FdDwcMatch_CustomKeysDat[idx].key_id) {
                key_list[key_count] = FdDwcMatch_CustomKeysDat[idx].key_id;
                key_count++;
            }
        }
    }
    switch (FdDwcMatch_GetCnt()->state) {
    case 0:
    case 1:
        break;
    case 3:
        if (FdDwcMatch_GetCnt()->host_profile_id == 0) {
            int n = FdDwcMatch_BuildFilter(filter_buf,
                                           FD_VOL_LOAD_S32(FdDwcMatch_GetCnt()->my_profile_id),
                                           FD_VOL_LOAD_U8(FdDwcMatch_GetCnt()->peer_limit),
                                           FD_VOL_LOAD_U8(FdDwcMatch_GetCnt()->match_type));
            if (FdDwcMatch_AuxGlobalDat.filter_str)
                OS_SNPrintf(filter_buf + n, 0x100 - n, FdDwcMatch_FmtAndFilterDat, FdDwcMatch_AuxGlobalDat.filter_str);
            break;
        }
        target_pid = FdDwcMatch_GetCnt()->host_profile_id;
    case 2:
    case 4:
    case 5:
        OS_SNPrintf(filter_buf, 0x100, FdDwcMatch_FmtPidFilterDat, FdDwcMatch_KeyPidDat, target_pid);
        FdDwcMatch_GetCnt()->search_profile_id = target_pid;
        break;
    }
    FdSb_Clear(FdDwcMatch_GetCnt()->sb_handle);
    for (idx = 0; idx < 5; idx++) {
        sb_err = FdSb_LimitUpdate(FdDwcMatch_GetCnt()->sb_handle, 1, 0, key_list, key_count, filter_buf, 6);
        if (sb_err == 0 || sb_err != 2)
            break;
    }
    if (sb_err == 0) {
        FdDwcMatchCnt *cnt = FdDwcMatch_GetCnt();
        cnt->sb_timeout_tick = FdOs_GetTick() + FD_SB_TIMEOUT_TICKS;
    }
    return sb_err;
}
