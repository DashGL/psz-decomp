// FUN_02029f4c - readable. matched: src/arm9/FUN_02029f4c.c
/* Compute the SSLv3 Finished MD5 digest with sender label and master-secret inner/outer pads. */
#include "psz_nns_arm_v4.h"

void CPSi_SslFinishedMd5(CpsSslConnection4 *ssl, void *out_digest, s32 is_peer)
{
    u8 pad_buf[CPS_SSL_MD5_PAD_LEN];

    if (ssl->is_server ^ is_peer)
        CPSi_Md5Update(&ssl->hs_md5_ctx, NNS4_CU8_PTR(k_CpsSslServerLabel), CPS_SSL_FIN_HASH_LABEL_LEN);
    else
        CPSi_Md5Update(&ssl->hs_md5_ctx, NNS4_CU8_PTR(k_CpsSslClientLabel), CPS_SSL_FIN_HASH_LABEL_LEN);
    CPSi_Md5Update(&ssl->hs_md5_ctx, ssl->master_secret, CPS_SSL_MASTER_SECRET_BYTES);
    MI_CpuFill8(pad_buf, CPS_SSL_PAD_INNER, CPS_SSL_MD5_PAD_LEN);
    CPSi_Md5Update(&ssl->hs_md5_ctx, pad_buf, CPS_SSL_MD5_PAD_LEN);
    CPSi_Md5Final4(&ssl->hs_md5_ctx, out_digest);
    CPSi_Md5Init4(&ssl->hs_md5_ctx);
    CPSi_Md5Update(&ssl->hs_md5_ctx, ssl->master_secret, CPS_SSL_MASTER_SECRET_BYTES);
    MI_CpuFill8(pad_buf, CPS_SSL_PAD_OUTER, CPS_SSL_MD5_PAD_LEN);
    CPSi_Md5Update(&ssl->hs_md5_ctx, pad_buf, CPS_SSL_MD5_PAD_LEN);
    CPSi_Md5Update(&ssl->hs_md5_ctx, NNS4_CU8_PTR(out_digest), CPS_SSL_MD5_DIGEST_BYTES);
    CPSi_Md5Final4(&ssl->hs_md5_ctx, out_digest);
}
