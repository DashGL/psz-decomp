// FUN_0202a430 - readable. matched: src/arm9/FUN_0202a430.c
/* Append the SSLv3 MD5 or SHA-1 MAC, RC4-encrypt the record, and advance write sequence number. */
#include "psz_nns_arm_v4.h"

s32 CPSi_SslEncryptRecord(CpsSslConnection4 *ssl, u8 *record_buf)
{
    u8 mac_pad[CPS_SSL_MD5_PAD_LEN];
    u8 *payload_ptr = record_buf + CPS_SSL_REC_HDR_LEN;
    s32 payload_len = NNS4_READ_BE16_BYTES(record_buf, 3);

    switch (ssl->cipher_suite) {
    case CPS_SSL_CIPHER_RC4_MD5_V4:
        CPSi_Md5Init4(&ssl->tmp_md5_ctx);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, ssl->write_mac_secret, CPS_SSL_MD5_DIGEST_BYTES);
        MI_CpuFill8(mac_pad, CPS_SSL_PAD_INNER, CPS_SSL_MD5_PAD_LEN);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, mac_pad, CPS_SSL_MD5_PAD_LEN);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, ssl->write_seq_num, CPS_SSL_SEQ_NUM_BYTES);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, record_buf, 1);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, record_buf + 3, payload_len + 2);
        CPSi_Md5Final4(&ssl->tmp_md5_ctx, payload_ptr + payload_len);
        CPSi_Md5Init4(&ssl->tmp_md5_ctx);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, ssl->write_mac_secret, CPS_SSL_MD5_DIGEST_BYTES);
        MI_CpuFill8(mac_pad, CPS_SSL_PAD_OUTER, CPS_SSL_MD5_PAD_LEN);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, mac_pad, CPS_SSL_MD5_PAD_LEN);
        CPSi_Md5Update(&ssl->tmp_md5_ctx, payload_ptr + payload_len, CPS_SSL_MD5_DIGEST_BYTES);
        CPSi_Md5Final4(&ssl->tmp_md5_ctx, payload_ptr + payload_len);
        payload_len += CPS_SSL_MD5_DIGEST_BYTES;
        break;
    case CPS_SSL_CIPHER_RC4_SHA1_V4:
        CPSi_Sha1Init4(&ssl->tmp_sha1_ctx);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, ssl->write_mac_secret, CPS_SSL_SHA1_DIGEST_BYTES);
        MI_CpuFill8(mac_pad, CPS_SSL_PAD_INNER, CPS_SSL_SHA1_PAD_LEN);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, mac_pad, CPS_SSL_SHA1_PAD_LEN);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, ssl->write_seq_num, CPS_SSL_SEQ_NUM_BYTES);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, record_buf, 1);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, record_buf + 3, payload_len + 2);
        CPSi_Sha1Final4(&ssl->tmp_sha1_ctx, payload_ptr + payload_len);
        CPSi_Sha1Init4(&ssl->tmp_sha1_ctx);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, ssl->write_mac_secret, CPS_SSL_SHA1_DIGEST_BYTES);
        MI_CpuFill8(mac_pad, CPS_SSL_PAD_OUTER, CPS_SSL_SHA1_PAD_LEN);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, mac_pad, CPS_SSL_SHA1_PAD_LEN);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, payload_ptr + payload_len, CPS_SSL_SHA1_DIGEST_BYTES);
        CPSi_Sha1Final4(&ssl->tmp_sha1_ctx, payload_ptr + payload_len);
        payload_len += CPS_SSL_SHA1_DIGEST_BYTES;
        break;
    }
    record_buf[3] = NNS4_U8(payload_len >> 8);
    record_buf[4] = NNS4_U8(payload_len);
    CPSi_Rc4Crypt4(ssl->write_rc4_ctx, record_buf + CPS_SSL_REC_HDR_LEN, payload_len);
    CPSi_SslIncrementSeqNum4(NNS4_U8_PTR(&ssl->read_mac_secret));
    return payload_len + CPS_SSL_REC_HDR_LEN;
}
