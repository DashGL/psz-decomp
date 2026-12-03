// FUN_020298a4 - readable. matched: src/arm9/FUN_020298a4.c
/* Parse an SSLv2 ClientHello, select a 3-byte cipher suite, and copy the challenge. */
#include "psz_nns_arm_v4.h"

void CPSi_SslHandleClientHelloV2(CpsSslConnection4 *ssl, const u8 *msg_body)
{
    s32 challenge_off, cipher_bytes;
    s32 session_bytes, challenge_len;
    u16 chosen_cipher;

    if (!CPSi_SslIsSupportedCipher4(msg_body[0], msg_body[1]))
        return;
    cipher_bytes = NNS4_READ_BE16_BYTES(msg_body, 2);
    chosen_cipher = NNS4_U16(CPSi_SslSelectCipherSuite4(msg_body + CPS_SSL_V2_HELLO_CIPHER_OFF, cipher_bytes / CPS_SSL_V2_CIPHER_STRIDE, CPS_SSL_V2_CIPHER_STRIDE));
    if (!chosen_cipher)
        return;
    ssl->cipher_suite = chosen_cipher;
    session_bytes = NNS4_READ_BE16_BYTES(msg_body, 4);
    challenge_len = NNS4_READ_BE16_BYTES(msg_body, 6);
    ssl->session_id_valid = 0;
    challenge_off = CPS_SSL_V2_HELLO_CIPHER_OFF + cipher_bytes + session_bytes;
    if (challenge_len >= CPS_SSL_RANDOM_LEN)
        MI_CpuCopy8(msg_body + challenge_off, ssl->client_random, CPS_SSL_RANDOM_LEN);
    else {
        MI_CpuFill8(ssl->client_random, 0, CPS_SSL_RANDOM_LEN - challenge_len);
        MI_CpuCopy8(msg_body + challenge_off, ssl->server_random - challenge_len, challenge_len);
    }
    ssl->ssl_state = CPS_SSL_STATE_CLIENT_HELLO;
}
