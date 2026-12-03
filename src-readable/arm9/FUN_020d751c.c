// FUN_020d751c - readable. matched: src/arm9/FUN_020d751c.c
/* Build and transmit a QR2 keepalive packet to the master server and record its timestamp. */
#include "psz_upper_v8.h"

void Qr2_SendKeepalive(Qr2Rec *rec)
{
    Qr2Buffer pkt_buf;
    pkt_buf.len = 0;
    Qr2_AddPacketHeader(pkt_buf.data, QR2_KEEPALIVE_PKT_TYPE, rec->instance_key);
    Gs_SendTo(rec->hbsock, pkt_buf.data, pkt_buf.len, 0, rec->master_addr, QR2_SOCKADDR_LEN);
    rec->last_keepalive = Gs_CurrentTime();
}
