// FUN_0202a94c - readable. matched: src/arm9/FUN_0202a94c.c
/* Read the next SSLv2 or SSLv3 record from TCP, allocate its buffer, and dispatch processing. */
#include "psz_nns_arm_v4.h"

s32 CPSi_SslReadHandshakeMsg(CpsSoc4 *soc)
{
    u32 rec_bytes;
    CpsSslConnection4 *ssl = soc->ssl_ctx;
    u8 *hdr_peek;
    u8 *rec_buf;

    do {
        hdr_peek = CPSi_TcpReadWait4(&rec_bytes, soc);
        if (!rec_bytes) {
            ssl->ssl_state = CPS_SSL_STATE_ERROR;
            return CPS_SSL_STATE_ERROR;
        }
    } while (rec_bytes < CPS_SSL_REC_HDR_LEN);
    if (hdr_peek[0] == CPS_SSL_V2_HELLO_TAG) {
        if (ssl->is_server && ssl->ssl_state == CPS_SSL_STATE_INIT) {
            rec_bytes = hdr_peek[1];
            CPSi_TcpConsume(2, soc);
            rec_buf = g_CpsAllocFn(rec_bytes);
            if (!rec_buf) {
                ssl->ssl_state = CPS_SSL_STATE_ERROR;
                return CPS_SSL_STATE_ERROR;
            }
            if (!CPSi_SslReadExact4(rec_buf, rec_bytes, soc) && rec_buf[0] == CPS_SSL_HS_CLIENT_HELLO)
                CPSi_SslHandleClientHelloV2(ssl, rec_buf + 1);
            else
                ssl->ssl_state = CPS_SSL_STATE_ERROR;
            CPSi_SslUpdateHandshakeHashes4(ssl, rec_buf, rec_bytes);
            g_CpsFreeFn4(rec_buf);
        } else
            ssl->ssl_state = CPS_SSL_STATE_ERROR;
    } else {
        rec_bytes = NNS4_READ_BE16_BYTES(hdr_peek, 3) + CPS_SSL_REC_HDR_LEN;
        if (rec_bytes > CPS_SSL_MAX_RECORD_LEN) {
            ssl->ssl_state = CPS_SSL_STATE_ERROR;
            return CPS_SSL_STATE_ERROR;
        }
        rec_buf = g_CpsAllocFn(rec_bytes);
        if (!rec_buf) {
            ssl->ssl_state = CPS_SSL_STATE_ERROR;
            return CPS_SSL_STATE_ERROR;
        }
        if (CPSi_SslReadExact4(rec_buf, rec_bytes, soc)) {
            g_CpsFreeFn4(rec_buf);
            ssl->ssl_state = CPS_SSL_STATE_ERROR;
            return CPS_SSL_STATE_ERROR;
        }
        CPSi_SslProcessRecord(ssl, rec_buf);
    }
    return ssl->ssl_state;
}
