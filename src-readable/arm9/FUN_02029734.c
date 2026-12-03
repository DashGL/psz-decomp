// FUN_02029734 - readable. matched: src/arm9/FUN_02029734.c
/* Parse an SSLv3 ServerHello, check session resumption, and record the chosen cipher. */
#include "psz_nns_arm_v4.h"

void CPSi_SslHandleServerHello(CpsSslConnection4 *ssl, const u8 *msg_body)
{
    u8 had_session;
    u8 sess_len;

    MI_CpuCopy8(msg_body + 2, ssl->server_random, CPS_SSL_RANDOM_LEN);
    had_session = ssl->session_id_valid;
    sess_len = msg_body[CPS_SSL_V3_HELLO_SESSION_OFF];
    msg_body = NNS4_SSL_CLIENT_HELLO_PKT_ADV(msg_body);
    if (had_session && sess_len == CPS_SSL_SESSION_ID_BYTES &&
        !MSL_MemCmp4(ssl->session_id, msg_body, CPS_SSL_SESSION_ID_BYTES))
        ssl->session_resumed = 1;
    else {
        if (had_session)
            CPSi_SslInvalidateSession4(ssl);
        if (!sess_len)
            ssl->session_id_valid = 0;
        else {
            MI_CpuCopy8(msg_body, ssl->session_id, CPS_SSL_SESSION_ID_BYTES);
            ssl->session_id_valid = 1;
        }
        ssl->session_resumed = 0;
    }
    ssl->cipher_suite = NNS4_U16(NNS4_READ_BE16_AT(msg_body, sess_len));
    ssl->ssl_state = CPS_SSL_STATE_SERVER_HELLO;
}
