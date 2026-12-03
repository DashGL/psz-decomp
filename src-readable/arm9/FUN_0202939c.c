// FUN_0202939c - readable. matched: src/arm9/FUN_0202939c.c
/* Hash a parsed X.509 TBS certificate, look up its issuer root CA, and verify the RSA signature. */
#include "psz_nns_arm_v4.h"

u32 CPSi_X509VerifyCertChain(CpsSslConnection4 *ssl)
{
    u32 err_flags = NNS4_SSL_CERT_TIME_ERR(ssl->cert_time_valid);
    const CpsX509KeyInfo4 *ca_key;

    if (ssl->cert_parse_err == -1)
        return err_flags | CPS_X509_ERR_BAD_CERT;
    switch (ssl->cert_sig_alg) {
    case CPS_X509_HASH_MD5:
        CPSi_Md5Init4(&ssl->tmp_md5_ctx);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, NNS4_CU8_PTR(ssl->cert_tbs_start), ssl->cert_tbs_end - ssl->cert_tbs_start);
        CPSi_Md5Final4(&ssl->tmp_md5_ctx, ssl->cert_digest);
        ssl->cert_digest_len = CPS_SSL_MD5_DIGEST_BYTES;
        break;
    case CPS_X509_HASH_SHA1:
        CPSi_Sha1Init4(&ssl->tmp_sha1_ctx);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, NNS4_CU8_PTR(ssl->cert_tbs_start), ssl->cert_tbs_end - ssl->cert_tbs_start);
        CPSi_Sha1Final4(&ssl->tmp_sha1_ctx, ssl->cert_digest);
        ssl->cert_digest_len = CPS_SSL_SHA1_DIGEST_BYTES;
        break;
    default:
        return err_flags | CPS_X509_ERR_BAD_ALG;
    }
    if (!(ca_key = CPSi_SslFindRootCa4(ssl, ssl->issuer_dn)))
        return err_flags | CPS_X509_ERR_NO_ROOT_CA;
    return err_flags | CPSi_X509VerifySignature(ssl, ca_key);
}
