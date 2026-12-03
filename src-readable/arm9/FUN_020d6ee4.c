// FUN_020d6ee4 - readable. matched: src/arm9/FUN_020d6ee4.c
/* Parse a QR2 key-list query packet and send either a single or multi-packet split response. */
#include "psz_upper_v9.h"

void Qr2_ProcessQueryPacket(Qr2Record *qrec, Qr2Buffer *out_buf, const u8 *in_pkt, s32 in_len, const NatNegSockAddr *sender)
{
    s32 split_state[QR2_SPLIT_BUF_WORDS];
    u8 query_flags = 0;
    const u8 *srv_keys = 0;
    const u8 *plr_keys = 0;
    const u8 *team_keys = 0;
    s32 srv_len;
    s32 plr_len;
    s32 team_len;

    if (in_len < 3)
        return;
    srv_len = *in_pkt++;
    in_len--;
    if (srv_len && srv_len != QR2_KEY_ALL_SENTINEL) {
        srv_keys = in_pkt;
        in_pkt += srv_len;
        in_len -= srv_len;
    }
    if (in_len < 2)
        return;
    plr_len = *in_pkt++;
    in_len--;
    if (plr_len && plr_len != QR2_KEY_ALL_SENTINEL) {
        plr_keys = in_pkt;
        in_pkt += plr_len;
        in_len -= plr_len;
    }
    if (in_len < 1)
        return;
    team_len = *in_pkt++;
    in_len--;
    if (team_len && team_len != QR2_KEY_ALL_SENTINEL) {
        team_keys = in_pkt;
        in_pkt += team_len;
        in_len -= team_len;
    }
    if (in_len < 0)
        return;
    if (in_len > 0)
        query_flags = *in_pkt;
    if ((query_flags & 1) == 1) {
        split_state[1] = 0;
        split_state[0] = 0;
        split_state[2] = 0;
        split_state[3] = 0;
        split_state[4] = 0;
        split_state[69] = 0;
        if (Qr2_BuildSplitResponse(qrec, out_buf, split_state) == 1) {
            do {
                Gs_SockSendTo(qrec->hbsock, out_buf, out_buf->len, 0, sender, QR2_SOCKADDR_LEN);
                out_buf->len = QR2_SPLIT_HDR_LEN;
                if (split_state[1] > QR2_SPLIT_MAX_PACKETS)
                    break;
            } while (Qr2_BuildSplitResponse(qrec, out_buf, split_state) == 1);
        }
    } else {
        Qr2_BuildQueryResponse(qrec, out_buf, srv_len, srv_keys, plr_len, plr_keys, team_len, team_keys);
        Gs_SockSendTo(qrec->hbsock, out_buf, out_buf->len, 0, sender, QR2_SOCKADDR_LEN);
    }
}
