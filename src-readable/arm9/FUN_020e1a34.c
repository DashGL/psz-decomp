// FUN_020e1a34 - readable. matched: src/arm9/FUN_020e1a34.c
/* Filter incoming GP buddy messages for DWC v3 matchmaking commands and forward them to the match handler. */
#include "psz_upper_v9.h"

void Dwc_OnGpBuddyMessage(void *gp_conn, const DwcGpBuddyMessage *msg)
{
    char ver_buf[DWC_BUDDY_MSG_VER_BUF_SIZE] = {0};
    char *cursor = msg->text;
    if (!Upper9_MemCmp(cursor, g_DwcBuddyMsgPrefix, Upper9_StrLen(g_DwcBuddyMsgPrefix))) {
        u32 ver_len;
        cursor += Upper9_StrLen(g_DwcBuddyMsgPrefix);
        ver_len = UPPER9_PTR_DIFF_U32(Upper9_StrChr(cursor, DWC_BUDDY_MSG_VER_CHAR), cursor);
        crt_strncpy(ver_buf, cursor, ver_len);
        if (ver_len <= DWC_BUDDY_MSG_VER_MAX_LEN && Upper9_StrToul(ver_buf, 0, 10) == DWC_BUDDY_MSG_PROTOCOL_VER) {
            cursor += ver_len + 1;
            if (!Upper9_MemCmp(cursor, g_DwcBuddyMsgCmdTag, Upper9_StrLen(g_DwcBuddyMsgCmdTag))) {
                s32 main_state = g_DwcMainCtrl->state;
                if (main_state == DWC_MAIN_STATE_MATCHING ||
                    (main_state == DWC_MAIN_STATE_CONNECTED &&
                     (g_DwcMainCtrl->match_type == DWC_MATCH_TYPE_FRIEND_SCC ||
                      g_DwcMainCtrl->match_type == DWC_MATCH_TYPE_SC_SV)))
                    DwcMatch_ProcessBuddyCmd(gp_conn, msg->profile_id, cursor + Upper9_StrLen(g_DwcBuddyMsgCmdTag));
            }
        }
    }
}
