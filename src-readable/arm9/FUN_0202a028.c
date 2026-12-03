// FUN_0202a028 - readable. matched: src/arm9/FUN_0202a028.c
/* Compute the SSLv3 Finished SHA-1 digest with sender label and master-secret inner/outer pads. */
#include "psz_nns_arm_v4.h"

void CPSi_SslFinishedSha1(CpsSslConnection4 *ssl, void *out_digest, s32 is_peer)
{
    u8 pad_buf[CPS_SSL_SHA1_PAD_LEN];

    if (ssl->is_server ^ is_peer)
        CPSi_Sha1Update(&ssl->hs_sha1_ctx, NNS4_CU8_PTR(k_CpsSslServerLabel), CPS_SSL_FIN_HASH_LABEL_LEN);
    else
        CPSi_Sha1Update(&ssl->hs_sha1_ctx, NNS4_CU8_PTR(k_CpsSslClientLabel), CPS_SSL_FIN_HASH_LABEL_LEN);
    CPSi_Sha1Update(&ssl->hs_sha1_ctx, ssl->master_secret, CPS_SSL_MASTER_SECRET_BYTES);
    MI_CpuFill8(pad_buf, CPS_SSL_PAD_INNER, CPS_SSL_SHA1_PAD_LEN);
    CPSi_Sha1Update(&ssl->hs_sha1_ctx, pad_buf, CPS_SSL_SHA1_PAD_LEN);
    CPSi_Sha1Final4(&ssl->hs_sha1_ctx, out_digest);
    CPSi_Sha1Init4(&ssl->hs_sha1_ctx);
    CPSi_Sha1Update(&ssl->hs_sha1_ctx, ssl->master_secret, CPS_SSL_MASTER_SECRET_BYTES);
    MI_CpuFill8(pad_buf, CPS_SSL_PAD_OUTER, CPS_SSL_SHA1_PAD_LEN);
    CPSi_Sha1Update(&ssl->hs_sha1_ctx, pad_buf, CPS_SSL_SHA1_PAD_LEN);
    CPSi_Sha1Update(&ssl->hs_sha1_ctx, NNS4_CU8_PTR(out_digest), CPS_SSL_SHA1_DIGEST_BYTES);
    CPSi_Sha1Final4(&ssl->hs_sha1_ctx, out_digest);
}
