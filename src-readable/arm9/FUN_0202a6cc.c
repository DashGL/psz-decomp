// FUN_0202a6cc - readable. matched: src/arm9/FUN_0202a6cc.c
/* Decrypt and dispatch an incoming SSLv3 record, retaining buffer ownership for application data. */
#include "psz_nns_arm_v4.h"

void CPSi_SslProcessRecord(CpsSslConnection4 *ssl, u8 *record_buf)
{
    u8 *body_ptr;
    u32 cur_state = ssl->ssl_state, rec_len, rec_type;
    u32 hs_len;
    s32 hs_type;

    if (cur_state == CPS_SSL_STATE_ERROR) {
        g_CpsFreeFn4Unk(record_buf);
        return;
    }
    rec_len = NNS4_READ_BE16_BYTES_U(record_buf, 3) + CPS_SSL_REC_HDR_LEN;
    rec_type = record_buf[0];
    if (NNS4_SSL_NEEDS_DECRYPT(cur_state, rec_type, rec_len)) {
        rec_len = CPSi_SslDecryptRecord4(ssl, record_buf);
        cur_state = ssl->ssl_state;
        if (cur_state == CPS_SSL_STATE_ERROR) {
            g_CpsFreeFn4Unk(record_buf);
            return;
        }
    }
    body_ptr = record_buf + CPS_SSL_REC_HDR_LEN;
    rec_len -= CPS_SSL_REC_HDR_LEN;
    switch (rec_type) {
    case CPS_SSL_REC_CHANGE_CIPHER:
        if (!ssl->read_mac_secret) {
            ssl->ssl_state = CPS_SSL_STATE_ERROR;
            break;
        }
        MI_CpuFill8(ssl->read_seq_num, 0, CPS_SSL_SEQ_NUM_BYTES);
        ssl->ssl_state = CPS_SSL_STATE_CHANGE_CIPHER;
        break;
    case CPS_SSL_REC_ALERT:
        if (body_ptr[0] == CPS_SSL_ALERT_FATAL)
            ssl->ssl_state = CPS_SSL_STATE_ERROR;
        break;
    case CPS_SSL_REC_HANDSHAKE:
        do {
            hs_type = body_ptr[0];
            hs_len = NNS4_READ_BE24_SHIFT(body_ptr, 1);
            body_ptr += CPS_SSL_HS_HDR_LEN;
            switch (hs_type) {
            case CPS_SSL_HS_CLIENT_HELLO:
                if (ssl->is_server && cur_state == CPS_SSL_STATE_INIT)
                    CPSi_SslHandleClientHelloV3(ssl, body_ptr);
                break;
            case CPS_SSL_HS_CLIENT_KEY_EXCHANGE:
                CPSi_SslCompleteKeyExchange4(ssl, body_ptr);
                break;
            case CPS_SSL_HS_SERVER_HELLO:
                CPSi_SslHandleServerHello(ssl, body_ptr);
                break;
            case CPS_SSL_HS_CERTIFICATE:
                CPSi_SslHandleCertificate(ssl, body_ptr);
                ssl->cert_requested = 0;
                break;
            case CPS_SSL_HS_CERT_REQUEST:
                ssl->cert_requested = 1;
                break;
            case CPS_SSL_HS_SERVER_HELLO_DONE:
                ssl->ssl_state = CPS_SSL_STATE_SERVER_DONE;
                break;
            case CPS_SSL_HS_FINISHED:
                CPSi_SslHandleFinished(ssl, body_ptr);
                break;
            default:
                ssl->ssl_state = CPS_SSL_STATE_ERROR;
                break;
            }
            CPSi_SslUpdateHandshakeHashes4(ssl, body_ptr - CPS_SSL_HS_HDR_LEN, hs_len + CPS_SSL_HS_HDR_LEN);
            body_ptr += hs_len;
            rec_len -= hs_len + CPS_SSL_HS_HDR_LEN;
            if (!rec_len)
                break;
            cur_state = ssl->ssl_state;
        } while (cur_state != CPS_SSL_STATE_ERROR);
        break;
    case CPS_SSL_REC_APPDATA:
        ssl->rx_buf = record_buf;
        ssl->rx_offset = CPS_SSL_REC_HDR_LEN;
        ssl->rx_len = rec_len + CPS_SSL_REC_HDR_LEN;
        ssl->rx_ready = 1;
        return;
    default:
        ssl->ssl_state = CPS_SSL_STATE_ERROR;
        break;
    }
    g_CpsFreeFn4Unk(record_buf);
}
