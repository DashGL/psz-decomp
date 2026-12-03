// FUN_0202996c - readable. matched: src/arm9/FUN_0202996c.c
/* Parse an SSLv3 ClientHello, load client random/session ID, and pick a cipher suite. */
#include "psz_nns_arm_v4.h"

void CPSi_SslHandleClientHelloV3(CpsSslConnection4 *ssl, const u8 *msg_body)
{
    u8 sess_len;
    const u8 *sess_ptr;
    u16 chosen_cipher;

    if (!CPSi_SslIsSupportedCipher4(msg_body[0], msg_body[1]))
        return;
    MI_CpuCopy8(msg_body + 2, ssl->client_random, CPS_SSL_RANDOM_LEN);
    sess_len = msg_body[CPS_SSL_V3_HELLO_SESSION_OFF];
    sess_ptr = msg_body + CPS_SSL_V3_HELLO_SESSION_OFF + 1;
    if (sess_len != CPS_SSL_SESSION_ID_BYTES)
        ssl->session_id_valid = 0;
    else {
        MI_CpuCopy8(sess_ptr, ssl->session_id, CPS_SSL_SESSION_ID_BYTES);
        CPSi_SslLookupSessionCache4(ssl);
    }
    msg_body = sess_ptr + sess_len;
    chosen_cipher = CPSi_SslSelectCipherSuite4(msg_body + 2, NNS4_READ_BE16_BYTES(msg_body, 0) / CPS_SSL_V3_CIPHER_STRIDE, CPS_SSL_V3_CIPHER_STRIDE);
    ssl->cipher_suite = chosen_cipher;
    if (chosen_cipher)
        ssl->ssl_state = CPS_SSL_STATE_CLIENT_HELLO;
}
