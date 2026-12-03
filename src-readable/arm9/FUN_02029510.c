// FUN_02029510 - readable. matched: src/arm9/FUN_02029510.c
/* Parse and verify the server's X.509 certificate chain, check hostname, and invoke cert callback. */
#include "psz_nns_arm_v4.h"

void CPSi_SslHandleCertificate(CpsSslConnection4 *ssl, const u8 *msg_cursor)
{
    u32 parse_mode, err_low, verify_res, chain_rem, cert_depth, cert_len;
    CpsRtcDate4 rtc_date;
    const u8 *issuer_ptr;

    chain_rem = NNS4_READ_BE24_BYTES(msg_cursor, 0);
    msg_cursor += 3;
    ssl->cert_parse_err = ~0u;
    RTC_GetDate4(&rtc_date);
    ssl->current_ymd = ((rtc_date.year + CPS_X509_RTC_YEAR_BASE) << 16) + (rtc_date.month << 8) + rtc_date.day;
    ssl->subject_dn[0] = 0;
    ssl->server_exponent_len = 0;
    ssl->server_modulus_len = 0;
    parse_mode = 0;
    cert_depth = 0;
    for (;;) {
        cert_len = NNS4_READ_BE24_BYTES(msg_cursor, 0);
        msg_cursor += 3;
        ssl->cert_sig_alg = ~0u;
        ssl->cert_key_parsed = 0;
        ssl->cert_requested = 0;
        ssl->cert_time_valid = 0;
        ssl->subject_dn[0] = 0;
        ssl->issuer_dn[0] = 0;
        ssl->common_name[0] = 0;
        chain_rem -= cert_len + 3;
        ssl->cert_der_ptr = NNS4_U32(msg_cursor);
        ssl->cert_der_len = cert_len;
        if (CPSi_X509ParseCert4(ssl, &msg_cursor, 0, 0, parse_mode) ||
            ssl->server_modulus_len < CPS_X509_MIN_MODULUS_LEN || !ssl->server_exponent_len) {
            ssl->ssl_state = CPS_SSL_STATE_ERROR;
            return;
        }
        verify_res = CPSi_X509VerifyCertChain(ssl);
        if (!cert_depth && ssl->expected_host) {
            if (CPSi_MatchCertHostname4(ssl->expected_host, ssl->common_name))
                verify_res |= CPS_X509_ERR_HOST_MISMATCH;
        }
        err_low = verify_res & 0xff;
        if (err_low == CPS_X509_ERR_NO_ROOT_CA && chain_rem) {
            issuer_ptr = msg_cursor + 3;
            ssl->cert_key_parsed = 0;
            if (CPSi_X509ParseCert4(ssl, &issuer_ptr, 0, 0, 2)) {
                ssl->ssl_state = CPS_SSL_STATE_ERROR;
                return;
            }
            verify_res = (verify_res & ~0xffu) | CPSi_X509VerifySignature(ssl, NNS4_CPTR(ssl->issuer_key_info));
        }
        if (ssl->cert_callback)
            verify_res = ssl->cert_callback(verify_res, ssl, cert_depth);
        cert_depth++;
        if (err_low && !verify_res && chain_rem)
            parse_mode = 1;
        else
            break;
    }
    if (!verify_res)
        ssl->ssl_state = CPS_SSL_STATE_CERT_OK;
    else
        ssl->ssl_state = CPS_SSL_STATE_ERROR;
}
