// FUN_02029d44 - readable. matched: src/arm9/FUN_02029d44.c
/* Derive the SSLv3 key block from master secret and randoms, then initialize both RC4 ciphers. */
#include "psz_nns_arm_v4.h"

void CPSi_SslDeriveKeyMaterial(CpsSslConnection4 *ssl)
{
    s32 mac_bytes, key_bytes, iv_bytes, block_bytes, blk_idx, rep_idx;
    u8 label_char;
    u8 sha_digest[CPS_SSL_SHA1_DIGEST_BYTES];

    switch (ssl->cipher_suite) {
    case CPS_SSL_CIPHER_RC4_MD5_V4:
        mac_bytes = CPS_SSL_MD5_DIGEST_BYTES;
        key_bytes = CPS_SSL_MD5_DIGEST_BYTES;
        iv_bytes = 0;
        break;
    case CPS_SSL_CIPHER_RC4_SHA1_V4:
        mac_bytes = CPS_SSL_SHA1_DIGEST_BYTES;
        key_bytes = CPS_SSL_MD5_DIGEST_BYTES;
        iv_bytes = 0;
        break;
    }
    block_bytes = (mac_bytes + key_bytes + iv_bytes) * 2;
    for (blk_idx = 0; blk_idx * CPS_SSL_MD5_DIGEST_BYTES < block_bytes; blk_idx++) {
        CPSi_Sha1Init4(&ssl->tmp_sha1_ctx);
        label_char = 'A' + blk_idx;
        for (rep_idx = 0; rep_idx < blk_idx + 1; rep_idx++)
            CPSi_Sha1Update(&ssl->tmp_sha1_ctx, &label_char, 1);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, ssl->master_secret, CPS_SSL_MASTER_SECRET_BYTES);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, ssl->server_random, CPS_SSL_RANDOM_LEN);
        CPSi_Sha1Update(&ssl->tmp_sha1_ctx, ssl->client_random, CPS_SSL_RANDOM_LEN);
        CPSi_Sha1Final4(&ssl->tmp_sha1_ctx, sha_digest);
        CPSi_Md5Init4(NNS4_SSL_TMP_MD5_CTX(ssl));
        CPSi_Md5Update(NNS4_SSL_TMP_MD5_CTX(ssl), ssl->master_secret, CPS_SSL_MASTER_SECRET_BYTES);
        CPSi_Md5Update(NNS4_SSL_TMP_MD5_CTX(ssl), sha_digest, CPS_SSL_SHA1_DIGEST_BYTES);
        CPSi_Md5Final4(NNS4_SSL_TMP_MD5_CTX(ssl), ssl->session_id + blk_idx * CPS_SSL_MD5_DIGEST_BYTES);
    }
    if (ssl->is_server) {
        u8 *client_mac = ssl->session_id;
        u8 *server_mac = client_mac + mac_bytes;

        ssl->read_mac_secret = client_mac;
        ssl->read_key = client_mac + mac_bytes * 2;
        ssl->write_mac_secret = server_mac;
        ssl->write_key = server_mac + mac_bytes + key_bytes;
    } else {
        u8 *client_mac = ssl->session_id;
        u8 *server_mac = client_mac + mac_bytes;

        ssl->write_mac_secret = client_mac;
        ssl->write_key = client_mac + mac_bytes * 2;
        ssl->read_mac_secret = server_mac;
        ssl->read_key = server_mac + mac_bytes + key_bytes;
    }
    CPSi_Rc4Init4(ssl->read_rc4_ctx, ssl->read_key, CPS_SSL_MD5_DIGEST_BYTES);
    CPSi_Rc4Init4(ssl->write_rc4_ctx, ssl->write_key, CPS_SSL_MD5_DIGEST_BYTES);
}
