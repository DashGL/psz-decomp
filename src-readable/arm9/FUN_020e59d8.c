// FUN_020e59d8 - readable. matched: src/arm9/FUN_020e59d8.c
/* Send a DWC matchmaking control command over QR2 or GP buddy message and cache retry state for tracked commands. */
#include "psz_arm9_final_d.h"

int FdDwcMatch_SendCommand(int cmd_id, u32 profile_id, u32 ip, u16 port, const u32 *data, int word_count)
{
    char msg_buf[0x200];
    char elem_buf[0x10];
    int idx, status;
    int msg_len = 0;

    if (FdDwcMatch_GetCnt()->match_type == 0 ||
        ((FdDwcMatch_GetCnt()->match_type == 3 || FdDwcMatch_GetCnt()->suspend_flag) && cmd_id == 6))
        status = FdDwcMatch_SendQr2Cmd(cmd_id, ip, port, data, word_count);
    else {
        if (data && word_count) {
            msg_len = OS_SNPrintf(msg_buf, 0x200, FdDwcMatch_FmtIntDat, data[0]);
            for (idx = 1; idx < word_count; idx++) {
                int part_len = OS_SNPrintf(elem_buf, 0x10, FdDwcMatch_FmtNextIntDat, data[idx]);
                if (FD_AS_U32(msg_len + part_len + 1) > 0x200)
                    break;
                MI_CpuCopy8(elem_buf, msg_buf + msg_len, part_len);
                msg_len += part_len;
            }
        }
        msg_buf[msg_len] = 0;
        status = FdDwcMatch_SendGpCmd(FdDwcMatch_GetCnt()->gp_conn, cmd_id, profile_id, msg_buf);
    }
    if (cmd_id == 2 || cmd_id == 6 || FD_AS_U8(cmd_id + FD_CMD_TRACKED_OFFSET) <= 1) {
        FdDwcMatch_GetCnt()->cmd_id = cmd_id;
        FdDwcMatch_GetCnt()->cmd_port = port;
        FdDwcMatch_GetCnt()->cmd_ip = ip;
        FdDwcMatch_GetCnt()->cmd_profile_id = profile_id;
        FdDwcMatch_GetCnt()->cmd_len = word_count;
        FdDwcMatch_GetCnt()->cmd_send_tick = FdOs_GetTick();
        if (data && word_count)
            MI_CpuCopy32(data, FdDwcMatch_GetCnt()->cmd_data, word_count << 2);
    }
    return status;
}
