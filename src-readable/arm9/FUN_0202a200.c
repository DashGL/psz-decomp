// FUN_0202a200 - readable. matched: src/arm9/FUN_0202a200.c
/* Decrypt an SSLv3 record with RC4, verify its MD5 or SHA-1 MAC, and advance the read sequence. */
#include "psz_nns_arm_v4.h"

s32 CPSi_SslDecryptRecord(CpsSslConnection4 *ssl, u8 *record_buf)
{
    u8 mac_digest[CPS_SSL_SHA1_DIGEST_BYTES];
    u8 mac_pad[CPS_SSL_MD5_PAD_LEN];
    s32 payload_len = CPSi_SslRc4CryptRecord4(ssl, record_buf + CPS_SSL_REC_HDR_LEN, NNS4_READ_BE16_BYTES_U(record_buf, 3));
    s32 mac_bytes;

    switch (ssl->cipher_suite) {
    case CPS_SSL_CIPHER_RC4_MD5_V4:
        payload_len -= CPS_SSL_MD5_DIGEST_BYTES;
        record_buf[3] = payload_len >> 8;
        record_buf[4] = payload_len;
        CPSi_Md5Init4(&ssl->tmp_md5_ctx);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, ssl->read_mac_secret, CPS_SSL_MD5_DIGEST_BYTES);
        MI_CpuFill8(mac_pad, CPS_SSL_PAD_INNER, CPS_SSL_MD5_PAD_LEN);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, mac_pad, CPS_SSL_MD5_PAD_LEN);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, ssl->read_seq_num, CPS_SSL_SEQ_NUM_BYTES);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, record_buf, 1);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, record_buf + 3, payload_len + 2);
        CPSi_Md5Final4(&ssl->tmp_md5_ctx, mac_digest);
        CPSi_Md5Init4(&ssl->tmp_md5_ctx);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, ssl->read_mac_secret, CPS_SSL_MD5_DIGEST_BYTES);
        MI_CpuFill8(mac_pad, CPS_SSL_PAD_OUTER, CPS_SSL_MD5_PAD_LEN);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, mac_pad, CPS_SSL_MD5_PAD_LEN);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, mac_digest, CPS_SSL_MD5_DIGEST_BYTES);
        CPSi_Md5Final4(&ssl->tmp_md5_ctx, mac_digest);
        mac_bytes = CPS_SSL_MD5_DIGEST_BYTES;
        break;
    case CPS_SSL_CIPHER_RC4_SHA1_V4:
        payload_len -= CPS_SSL_SHA1_DIGEST_BYTES;
        record_buf[3] = payload_len >> 8;
        record_buf[4] = payload_len;
        CPSi_Sha1Init4(&ssl->tmp_sha1_ctx);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, ssl->read_mac_secret, CPS_SSL_SHA1_DIGEST_BYTES);
        MI_CpuFill8(mac_pad, CPS_SSL_PAD_INNER, CPS_SSL_SHA1_PAD_LEN);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, mac_pad, CPS_SSL_SHA1_PAD_LEN);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, ssl->read_seq_num, CPS_SSL_SEQ_NUM_BYTES);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, record_buf, 1);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, record_buf + 3, payload_len + 2);
        CPSi_Sha1Final4(&ssl->tmp_sha1_ctx, mac_digest);
        CPSi_Sha1Init4(&ssl->tmp_sha1_ctx);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, ssl->read_mac_secret, CPS_SSL_SHA1_DIGEST_BYTES);
        MI_CpuFill8(mac_pad, CPS_SSL_PAD_OUTER, CPS_SSL_SHA1_PAD_LEN);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, mac_pad, CPS_SSL_SHA1_PAD_LEN);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, mac_digest, CPS_SSL_SHA1_DIGEST_BYTES);
        CPSi_Sha1Final4(&ssl->tmp_sha1_ctx, mac_digest);
        mac_bytes = CPS_SSL_SHA1_DIGEST_BYTES;
        break;
    }
    if (MSL_MemCmp4(record_buf + CPS_SSL_REC_HDR_LEN + payload_len, mac_digest, mac_bytes))
        ssl->ssl_state = CPS_SSL_STATE_ERROR;
    CPSi_SslIncrementSeqNum4(NNS4_U8_PTR(&ssl->hs_sha1_ctx));
    return payload_len + CPS_SSL_REC_HDR_LEN;
}
