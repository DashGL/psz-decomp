// FUN_020e5be0 - readable. matched: src/arm9/FUN_020e5be0.c
/* Format a versioned matchmaking command header with payload and send via GP buddy msg. */
#include "psz_upper_v6.h"

s32 DwcMatch_SendBuddyMessage(void *gp_conn, char cmd_code, s32 target_pid, const char *payload_str)
{
    char msg_buf[DWC_MATCH_BUDDY_BUF_SIZE];
    s32 hdr_len = OS_SNPrintf(
        msg_buf,
        DWC_MATCH_BUDDY_BUF_SIZE,
        g_DwcBuddyMsgFmt,
        g_DwcBuddyMsgPrefix,
        DWC_MATCH_PROTO_VERSION,
        g_DwcBuddyMsgSuffix);
    char *body_dst;
    msg_buf[hdr_len] = cmd_code;
    body_dst = &msg_buf[1] + hdr_len;
    (&msg_buf[1])[hdr_len] = 0;
    if (payload_str) {
        s32 copy_len = Upper6_StrLen(payload_str);
        if (UPPER6_TO_U32(hdr_len + 2 + copy_len) > DWC_MATCH_BUDDY_BUF_SIZE)
            copy_len = (DWC_MATCH_BUDDY_BUF_SIZE - 1) - (hdr_len + 1);
        MI_CpuCopy8(payload_str, body_dst, copy_len);
        body_dst[copy_len] = 0;
    }
    return Upper6_Gp_SendBuddyMsg(gp_conn, target_pid, msg_buf);
}
