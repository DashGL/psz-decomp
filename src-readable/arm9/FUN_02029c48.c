// FUN_02029c48 - readable. matched: src/arm9/FUN_02029c48.c
/* Compute one 16-byte SSLv3 master-secret PRF block from label, secret, and randoms. */
#include "psz_nns_arm_v4.h"

void CPSi_SslMasterHashBlock(u8 *out_digest, const char *label, CpsSslConnection4 *ssl)
{
    u8 sha1_digest[CPS_SSL_SHA1_DIGEST_BYTES];

    CPSi_Sha1Init4(&ssl->tmp_sha1_ctx);
    CPSi_Sha1Update(&ssl->tmp_sha1_ctx, NNS4_CU8_PTR(label), MSL_StrLen4(label));
    CPSi_Sha1Update(&ssl->tmp_sha1_ctx, ssl->master_secret, CPS_SSL_MASTER_SECRET_BYTES);
    CPSi_Sha1Update(&ssl->tmp_sha1_ctx, ssl->client_random, CPS_SSL_RANDOM_LEN * 2);
    CPSi_Sha1Final4(&ssl->tmp_sha1_ctx, sha1_digest);
    CPSi_Md5Init4(&ssl->tmp_md5_ctx);
    CPSi_Md5Update(&ssl->tmp_md5_ctx, ssl->master_secret, CPS_SSL_MASTER_SECRET_BYTES);
    CPSi_Md5Update(&ssl->tmp_md5_ctx, sha1_digest, CPS_SSL_SHA1_DIGEST_BYTES);
    CPSi_Md5Final4(&ssl->tmp_md5_ctx, out_digest);
}
