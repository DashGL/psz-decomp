// FUN_0202ade4 - readable. matched: src/arm9/FUN_0202ade4.c
/* Build and transmit an SSLv3 ClientHello with client random, cached session ID, and ciphers. */
#include "psz_nns_arm_v4.h"

void CPSi_SslSendClientHello(CpsSoc4 *soc)
{
    CpsSslConnection4 *ssl = soc->ssl_ctx;
    u8 *rec_buf = g_CpsAllocFn(CPS_SSL_CLIENT_HELLO_ALLOC);
    u8 *cursor;
    u32 unix_time, suite_idx;
    s32 body_len;

    if (!rec_buf) {
        ssl->ssl_state = CPS_SSL_STATE_ERROR;
        return;
    }
    rec_buf[9] = CPS_SSL_VERSION_MAJOR_V4;
    rec_buf[10] = CPS_SSL_VERSION_MINOR_V4;
    unix_time = CPSi_SslGetUnixTime4();
    ssl->client_random[0] = NNS4_U32_BYTE3(unix_time);
    ssl->client_random[1] = NNS4_U32_BYTE2(unix_time);
    ssl->client_random[2] = NNS4_U32_BYTE1(unix_time);
    ssl->client_random[3] = NNS4_U32_BYTE0(unix_time);
    CPSi_SslGenerateRandomNonZero(ssl->client_random + 4, CPS_SSL_RANDOM_BYTES_LEN);
    MI_CpuCopy8(ssl->client_random, rec_buf + 11, CPS_SSL_RANDOM_LEN);
    CPSi_SslFindSessionCache(ssl, soc->remote_ip, soc->remote_port);
    if (!ssl->session_id_valid) {
        rec_buf[43] = 0;
        cursor = rec_buf + 44;
    } else {
        rec_buf[43] = CPS_SSL_SESSION_ID_BYTES;
        MI_CpuCopy8(ssl->session_id, rec_buf + 44, CPS_SSL_SESSION_ID_BYTES);
        cursor = rec_buf + 76;
    }
    cursor[0] = 0;
    cursor[1] = 4;
    cursor += 2;
    for (suite_idx = 0; suite_idx < CPS_SSL_CIPHER_SUITE_COUNT; suite_idx++) {
        cursor[0] = NNS4_U8(NNS4_S32(g_CpsSslCipherList[suite_idx]) >> 8);
        cursor[1] = NNS4_U8(g_CpsSslCipherList[suite_idx]);
        cursor += 2;
    }
    cursor[0] = 1;
    body_len = NNS4_PTR_DIFF(cursor + 2, rec_buf);
    suite_idx = NNS4_U32(body_len - CPS_SSL_REC_HDR_LEN);
    cursor[1] = 0;
    body_len = NNS4_S32(suite_idx - CPS_SSL_HS_HDR_LEN);
    rec_buf[0] = CPS_SSL_REC_HANDSHAKE;
    rec_buf[1] = CPS_SSL_VERSION_MAJOR_V4;
    rec_buf[2] = CPS_SSL_VERSION_MINOR_V4;
    rec_buf[3] = NNS4_U8(NNS4_S32(suite_idx) >> 8);
    rec_buf[4] = NNS4_U8(suite_idx);
    rec_buf[5] = CPS_SSL_HS_CLIENT_HELLO;
    rec_buf[6] = NNS4_U32_BYTE2(body_len);
    rec_buf[7] = NNS4_U32_BYTE1(body_len);
    rec_buf[8] = NNS4_U32_BYTE0(body_len);
    CPSi_TcpSendRaw(rec_buf, NNS4_S32(suite_idx) + CPS_SSL_REC_HDR_LEN, 0, 0, soc);
    CPSi_SslUpdateHandshakeHashes4(ssl, rec_buf + CPS_SSL_REC_HDR_LEN, NNS4_S32(suite_idx));
    g_CpsFreeFn4(rec_buf);
}
