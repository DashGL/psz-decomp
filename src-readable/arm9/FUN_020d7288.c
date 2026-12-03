// FUN_020d7288 - readable. matched: src/arm9/FUN_020d7288.c
/* Parse an incoming QR2/NatNeg UDP packet, handle query/challenge/keepalive/adderror/client-message commands, and reply. */
#include "psz_arm9_final_d.h"

void FdQr2_ParseQuery(FdQr2Rec *qrec, char *query, int len, void *sender)
{
    FdQr2Buffer buf;
    int idx, scanned;
    s8 pkt_type;
    s8 *req_key;
    char *body;

    buf.len = 0;
    if (!qrec)
        qrec = FdQr2_ActiveRecDat;

    if (FD_AS_S8(query[0]) == ';') {
        if (qrec->nn_internal_cb)
            qrec->nn_internal_cb(query, len, sender);
        return;
    }

    if (len < 7)
        return;
    if (FD_AS_U8(query[0]) != 0xfe || FD_AS_U8(query[1]) != 0xfd)
        return;

    if (qrec->listed_state > 0)
        qrec->listed_state = 0;

    pkt_type = FD_AS_S8(query[2]);
    req_key = FD_AS_PTR_AS(s8, query + 3);
    body = query + 7;
    len -= 7;

    FdQr2_BufInitHeader(&buf, pkt_type, req_key);

    switch (pkt_type) {
    case 9:
        if (FdQr2_HandlePreQuery(qrec, &buf, sender))
            break;
        return;

    case 0:
        if ((qrec->backend_options & 0x80) == 0x80) {
            u32 challenge;
            if (len < 4)
                return;
            challenge = FD_BSWAP32_U8(FD_READ_U32(body));
            body += 4;
            len -= 4;
            if (!FdQr2_ValidateChallenge(qrec, sender, challenge))
                return;
        }
        FdQr2_ProcessV2Query(qrec, &buf, body, len, sender);
        return;

    case 1:
        for (idx = 0; idx < 4; idx++) {
            if (req_key[idx] != qrec->instance_key[idx])
                return;
        }
        if (len >= 15) {
            FdCrt_SScanf(body + len - 15, FdQr2_BackendOptFmtDat, &scanned);
            qrec->backend_options = FD_AS_U8(scanned);
            if (qrec->public_addr_cb)
                FdQr2_HandlePublicAddr(qrec, body + len - 13);
        }
        FdQr2_SendChallengeResp(qrec, &buf, body, len);
        break;

    case 2:
        if (len > 32)
            len = 32;
        buf.buf[0] = 5;
        FdCrt_MemCopy(buf.buf + buf.len, body, len);
        buf.len += len;
        break;

    case 4:
        if (qrec->listed_state == -1)
            return;
        for (idx = 0; idx < 4; idx++) {
            if (req_key[idx] != qrec->instance_key[idx])
                return;
        }
        if (len < 2)
            return;
        qrec->listed_state = -1;
        qrec->add_error_cb(FD_AS_S8(body[0]), body + 1, qrec->udata);
        return;

    case 6:
        for (idx = 0; idx < 4; idx++) {
            if (req_key[idx] != qrec->instance_key[idx])
                return;
        }
        if (len < 4)
            return;
        buf.buf[0] = 7;
        __memcpy(buf.buf + buf.len, body, 4);
        buf.len += 4;
        __memcpy(&idx, body, 4);
        if (!FdQr2_CheckDupMsgKey(qrec, idx))
            FdQr2_ProcessClientMsg(qrec, body + 4, len - 4);
        break;

    default:
        return;
    }

    FdGs_SocketSendTo(qrec->hb_sock, buf.buf, buf.len, 0, sender, sizeof(FdSockAddrIn));
}
