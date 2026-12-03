// FUN_020e5b38 - readable. matched: src/arm9/FUN_020e5b38.c
/* Pack a DWC matchmaking control command with header and optional word payload and send via ServerBrowser. */
#include "psz_upper_v9.h"

s32 DwcMatch_SendCommand(u8 cmd_id, u32 dest_ip, u16 dest_port, const void *words, u32 word_count)
{
    DwcMatchCmdPacket pkt;
    s32 attempt;
    s32 status;
    if (word_count > DWC_MATCH_CMD_MAX_WORDS)
        word_count = DWC_MATCH_CMD_MAX_WORDS;
    if (words && word_count)
        MI_CpuCopy32(words, pkt.payload, word_count << 2);
    else
        word_count = 0;
    UPPER9_COPY_MATCH_MAGIC(&pkt, &g_DwcMatchCmdMagic);
    pkt.hdr.version = DWC_MATCH_CMD_VERSION;
    pkt.hdr.cmd = cmd_id;
    pkt.hdr.data_len = UPPER9_TO_U8(word_count << 2);
    pkt.hdr.port = DwcMatch_GetControl()->local_port;
    pkt.hdr.ip = DwcMatch_GetControl()->local_ip;
    pkt.hdr.profile_id = DwcMatch_GetControl()->profile_id;
    for (attempt = 0; attempt < DWC_MATCH_CMD_SEND_RETRIES; attempt++) {
        DwcMatchControl *ctrl = DwcMatch_GetControl();
        const char *addr_str = Gti2_AddressToString(dest_ip, 0, 0);
        status = Sb_BrowserSendNatNegMessage(ctrl->server_browser, addr_str, dest_port, &pkt, pkt.hdr.data_len + DWC_MATCH_CMD_HDR_SIZE);
        if (!status || status != 2)
            break;
    }
    return status;
}
