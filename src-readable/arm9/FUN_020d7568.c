// FUN_020d7568 - readable. matched: src/arm9/FUN_020d7568.c
/* Build and transmit a QR2 heartbeat advertisement to the master server, falling back to server-only keys on overflow. */
#include "psz_arm9_final_d.h"

void FdQr2_SendHeartbeat(FdQr2Rec *qrec, int state_changed)
{
    FdQr2Buffer packet, expanded;
    char key_label[20];
    int idx;

    packet.len = 0;
    FdQr2_BufInitHeader(&packet, 3, qrec->instance_key);
    for (idx = 0; idx < FdQr2_LocalIpCountDat; ++idx) {
        FdCrt_Sprintf(key_label, FdQr2_LocalIpFmtDat, idx);
        FdQr2_BufAddStr(&packet, key_label);
        FdQr2_BufAddStr(&packet, FdNet_InetNtoa(FdQr2_LocalIpListDat[idx]));
    }
    FdQr2_BufAddStr(&packet, FdQr2_LocalPortKeyDat);
    FdQr2_BufAddInt(&packet, qrec->qport);
    FdQr2_BufAddStr(&packet, FdQr2_NatNegKeyDat);
    FdQr2_BufAddStr(&packet, qrec->nat_negotiate ? FdQr2_OneStrDat : FdQr2_ZeroStrDat);
    if (state_changed) {
        FdQr2_BufAddStr(&packet, FdQr2_StateChangedKeyDat);
        FdQr2_BufAddInt(&packet, state_changed);
    }
    FdQr2_BufAddStr(&packet, FdQr2_GameNameKeyDat);
    FdQr2_BufAddStr(&packet, qrec->gamename);
    if (qrec->public_addr_cb) {
        FdQr2_BufAddStr(&packet, FdQr2_PublicIpKeyDat);
        FdQr2_BufAddInt(&packet, qrec->public_ip);
        FdQr2_BufAddStr(&packet, FdQr2_PublicPortKeyDat);
        FdQr2_BufAddInt(&packet, qrec->public_port);
    }
    if (state_changed != 2) {
        FdCrt_MemCopy(&expanded, &packet, packet.len);
        expanded.len = packet.len;
        FdQr2_AppendKeySections(qrec, &expanded, 255, 0, 255, 0, 255, 0);
        if (0x578 - expanded.len < 1) {
            expanded.len = packet.len;
            FdQr2_AppendKeySections(qrec, &expanded, 255, 0, 0, 0, 0, 0);
        }
        FdCrt_MemCopy(&packet, &expanded, expanded.len);
        packet.len = expanded.len;
    } else if (0x578 - packet.len >= 1) {
        idx = packet.len++;
        packet.buf[idx] = 0;
    }
    FdGs_SocketSendTo(qrec->hb_sock, &packet, packet.len, 0, &qrec->hb_addr, sizeof(FdSockAddrIn));
    qrec->last_hb_time = FdGs_CurrentTime();
    qrec->last_ka_time = qrec->last_hb_time;
    if (state_changed)
        qrec->user_state_changed = 0;
}
