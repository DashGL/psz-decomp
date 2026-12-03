// FUN_0202b4b0 - readable. matched: src/arm9/FUN_0202b4b0.c
/* Incrementally buffer one incoming SSLv3 record from TCP and process it once complete. */
#include "psz_nns_arm_v4.h"

void CPSi_SslPumpRecord(CpsSoc4 *soc)
{
    CpsSslConnection4 *ssl = soc->ssl_ctx;
    u32 chunk_len;
    u8 *tcp_data;
    s32 complete;

    if (!ssl->rx_buf) {
        u8 *hdr_ptr;

        if (soc->rcvbuf_len < CPS_SSL_REC_HDR_LEN)
            return;
        hdr_ptr = CPSi_TcpReadWait4(&chunk_len, soc);
        chunk_len = NNS4_READ_BE16_BYTES(hdr_ptr, 3) + CPS_SSL_REC_HDR_LEN;
        if (chunk_len > CPS_SSL_MAX_RECORD_LEN) {
            ssl->ssl_state = CPS_SSL_STATE_ERROR;
            return;
        }
        ssl->rx_buf = g_CpsAllocFn(chunk_len);
        if (!ssl->rx_buf) {
            ssl->ssl_state = CPS_SSL_STATE_ERROR;
            return;
        }
        ssl->rx_len = chunk_len;
        ssl->rx_offset = 0;
        ssl->rx_ready = 0;
    } else {
        if (!soc->rcvbuf_len)
            return;
    }
    tcp_data = CPSi_TcpReadWait4(&chunk_len, soc);
    if (chunk_len >= ssl->rx_len - ssl->rx_offset) {
        chunk_len = ssl->rx_len - ssl->rx_offset;
        complete = 1;
    } else
        complete = 0;
    MI_CpuCopy8(tcp_data, ssl->rx_buf + ssl->rx_offset, chunk_len);
    CPSi_TcpConsume(chunk_len, soc);
    if (complete) {
        CPSi_SslProcessRecord(ssl, ssl->rx_buf);
        if (!ssl->rx_ready)
            ssl->rx_buf = 0;
    } else
        ssl->rx_offset += chunk_len;
}
