// FUN_020e7d48 - readable. matched: src/arm9/FUN_020e7d48.c
/* Build and send a 4-byte reliable matchmaking sync command (type 2 or 3) to a peer. */
#include "psz_upper_v6.h"

void DwcMatch_SendSyncCommand(s32 target_aid, s32 cmd_type)
{
    u8 cmd_buf[DWC_TRANSPORT_SYNC_CMD_SIZE];
    switch (cmd_type) {
    case 2: {
        u8 slot_idx;
        DwcMatchCtrl *ctrl = Upper6_DwcMatch_GetCtrl();
        cmd_buf[0] = UPPER6_BOOL_SELECT(target_aid == ctrl->peer_aids[Upper6_DwcMatch_GetCtrl()->num_clients]);
        for (slot_idx = 1; slot_idx <= Upper6_DwcMatch_GetCtrl()->num_clients; slot_idx++) {
            if (target_aid == Upper6_DwcMatch_GetCtrl()->peer_aids[slot_idx]) {
                cmd_buf[1] = slot_idx;
                cmd_buf[2] = UPPER6_TO_U8(target_aid);
                break;
            }
        }
        break;
    }
    case 3:
        cmd_buf[0] = UPPER6_TO_U8(Upper6_DwcMatch_GetCtrl()->sync_token);
        cmd_buf[1] = UPPER6_TO_U8(UPPER6_SHIFT_RIGHT_S32(Upper6_DwcMatch_GetCtrl()->sync_token, 8));
        break;
    }
    Upper6_DwcTransport_SendRaw(cmd_type, target_aid, cmd_buf, DWC_TRANSPORT_SYNC_CMD_SIZE);
    Upper6_DwcMatch_GetCtrl()->sync_cmd_tick = Upper6_OsGetTick();
}
