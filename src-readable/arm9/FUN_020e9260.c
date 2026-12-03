// FUN_020e9260 - readable. matched: src/arm9/FUN_020e9260.c
/* Parse one or more framed DWC matchmaking control packets from raw UDP payload data and dispatch them. */
#include "psz_upper_v9.h"

void DwcMatch_ProcessIncomingPacket(const u8 *raw_data, u32 raw_len)
{
    u32 offset = 0;
    if (Dwc_GetMainState() == DWC_MAIN_STATE_MATCHING ||
        (Dwc_GetMainState() == DWC_MAIN_STATE_CONNECTED &&
         (DwcMatch_GetControl()->match_type == DWC_MATCH_TYPE_FRIEND_SCC ||
          DwcMatch_GetControl()->match_type == DWC_MATCH_TYPE_SC_SV))) {
        if (raw_len >= DWC_MATCH_CMD_HDR_SIZE) {
            const u8 *body_ptr = raw_data;
            DwcMatchCmdHeader hdr;
            u8 payload_buf[DWC_MATCH_CMD_DATA_SIZE];
            body_ptr += DWC_MATCH_CMD_HDR_SIZE;
            do {
                Upper9_CpuCopy8(raw_data, &hdr, DWC_MATCH_CMD_HDR_SIZE);
                if (Upper9_StrNCmp(hdr.magic, &g_DwcMatchCmdMagic, 4))
                    break;
                if (hdr.version != DWC_MATCH_CMD_VERSION)
                    break;
                Upper9_CpuCopy8(body_ptr, payload_buf, hdr.data_len);
                if (!DwcMatch_DispatchCommand(hdr.cmd, hdr.profile_id, hdr.ip, hdr.port, payload_buf, hdr.data_len >> 2))
                    break;
                offset += hdr.data_len + DWC_MATCH_CMD_HDR_SIZE;
            } while (offset + DWC_MATCH_CMD_HDR_SIZE <= raw_len);
        }
    }
}
