// FUN_0202a104 - readable. matched: src/arm9/FUN_0202a104.c
/* Verify the peer's SSLv3 Finished MD5 and SHA-1 digests and advance the SSL state. */
#include "psz_nns_arm_v4.h"

void CPSi_SslHandleFinished(CpsSslConnection4 *ssl, const u8 *peer_digest)
{
    u8 expected_digest[CPS_SSL_SHA1_DIGEST_BYTES];

    MI_CpuCopy8(&ssl->hs_md5_ctx, &ssl->tmp_md5_ctx, CPS_SSL_MD5_CTX_BYTES);
    CPSi_SslFinishedMd5(ssl, expected_digest, 1);
    MI_CpuCopy8(&ssl->tmp_md5_ctx, &ssl->hs_md5_ctx, CPS_SSL_MD5_CTX_BYTES);
    if (MSL_MemCmp4(peer_digest, expected_digest, CPS_SSL_MD5_DIGEST_BYTES)) {
        ssl->ssl_state = CPS_SSL_STATE_ERROR;
        return;
    }
    MI_CpuCopy8(&ssl->hs_sha1_ctx, &ssl->tmp_sha1_ctx, CPS_SSL_SHA1_CTX_BYTES);
    CPSi_SslFinishedSha1(ssl, expected_digest, 1);
    MI_CpuCopy8(&ssl->tmp_sha1_ctx, &ssl->hs_sha1_ctx, CPS_SSL_SHA1_CTX_BYTES);
    if (MSL_MemCmp4(peer_digest + CPS_SSL_MD5_DIGEST_BYTES, expected_digest, CPS_SSL_SHA1_DIGEST_BYTES))
        ssl->ssl_state = CPS_SSL_STATE_ERROR;
    else
        ssl->ssl_state = CPS_SSL_STATE_FINISHED;
}
