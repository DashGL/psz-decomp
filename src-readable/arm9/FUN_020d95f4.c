// FUN_020d95f4 - readable. matched: src/arm9/FUN_020d95f4.c
/* Connect to the master server, build and send a ServerList query packet with filter/fields/options, and allocate recv buffer. */
#include "psz_arm9_final_d.h"

int FdSb_ServerListSendRequest(FdSbServerList *list, const char *fields, const char *filter, u32 options, u32 max_servers)
{
    u8 packet[768];
    u32 pkt_len;
    u8 *cursor;

    if (list->state != 1)
        FdCrt_AssertFail(FdSb_AssertStateIdleDat, FdSb_AssertMsgDat, FdSb_AssertFileReqDat, 0x269);
    if (!fields)
        fields = FD_AS_CCHAR_PTR(&FdSb_EmptyByteDat);
    if (!filter)
        filter = FD_AS_CCHAR_PTR(&FdSb_EmptyByteDat);
    if (FdCrt_StrLen(fields) > 256)
        return 6;
    if (FdCrt_StrLen(filter) > 256)
        return 6;
    {
        int status = FdSb_ServerListConnectMaster(list);
        if (status)
            return status;
    }

    list->req_flags = options;
    FdSb_InitCryptChallenge(list);
    pkt_len = 2;
    cursor = packet + 2;
    FdSb_WriteByte(&cursor, 0, &pkt_len);
    FdSb_WriteByte(&cursor, 1, &pkt_len);
    FdSb_WriteByte(&cursor, 3, &pkt_len);
    FdSb_WriteU16(&cursor, list->query_from_ver, &pkt_len);
    FdSb_WriteStr(&cursor, list->query_for_game, &pkt_len);
    FdSb_WriteStr(&cursor, list->query_from_game, &pkt_len);
    FdSb_WriteBytes(&cursor, list->crypt_key, 8, &pkt_len);
    FdSb_WriteStr(&cursor, filter, &pkt_len);
    FdSb_WriteStr(&cursor, fields, &pkt_len);
    FdSb_WriteU32(&cursor, FD_BSWAP32_LR(options), &pkt_len);
    if (list->req_flags & 8)
        FdSb_WriteU32(&cursor, list->src_ip, &pkt_len);
    if (list->req_flags & 128)
        FdSb_WriteU16(&cursor, max_servers, &pkt_len);
    {
        u16 be_len = FD_HTONS(pkt_len);
        __memcpy(packet, &be_len, 2);
    }
    if (FdGs_SocketSend(list->sock, packet, pkt_len, 0) <= 0) {
        FdSb_ServerListClose(list);
        return 3;
    }
    list->state = 3;
    list->parse_stage = 0;
    if (!list->in_buf) {
        list->in_buf = FdGs_Malloc(4096);
        if (!list->in_buf)
            return 5;
        list->in_buf_len = 0;
    }
    return 0;
}
