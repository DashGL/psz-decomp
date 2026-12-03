// FUN_0202ac8c - readable. matched: src/arm9/FUN_0202ac8c.c
/* Send SSLv3 ChangeCipherSpec followed by an encrypted Finished handshake record. */
#include "psz_nns_arm_v4.h"

void CPSi_SslSendChangeCipherAndFinished(CpsSoc4 *soc)
{
    CpsSslConnection4 *ssl = soc->ssl_ctx;
    u8 *rec_buf = g_CpsAllocFn(CPS_SSL_CHANGE_AND_FIN_ALLOC);
    s32 enc_len;

    if (!rec_buf) {
        ssl->ssl_state = CPS_SSL_STATE_ERROR;
        return;
    }
    rec_buf[0] = CPS_SSL_REC_CHANGE_CIPHER;
    rec_buf[1] = CPS_SSL_VERSION_MAJOR_V4;
    rec_buf[2] = CPS_SSL_VERSION_MINOR_V4;
    rec_buf[3] = 0;
    rec_buf[4] = 1;
    rec_buf[5] = 1;
    MI_CpuFill8(ssl->write_seq_num, 0, CPS_SSL_SEQ_NUM_BYTES);
    rec_buf[6] = CPS_SSL_REC_HANDSHAKE;
    rec_buf[7] = CPS_SSL_VERSION_MAJOR_V4;
    rec_buf[8] = CPS_SSL_VERSION_MINOR_V4;
    rec_buf[9] = 0;
    rec_buf[10] = CPS_SSL_FINISHED_MSG_LEN;
    rec_buf[11] = CPS_SSL_HS_FINISHED;
    rec_buf[12] = 0;
    rec_buf[13] = 0;
    rec_buf[14] = CPS_SSL_FINISHED_BODY_LEN;
    MI_CpuCopy8(&ssl->hs_md5_ctx, &ssl->tmp_md5_ctx, CPS_SSL_MD5_CTX_BYTES);
    CPSi_SslFinishedMd5(ssl, rec_buf + 15, 0);
    MI_CpuCopy8(&ssl->tmp_md5_ctx, &ssl->hs_md5_ctx, CPS_SSL_MD5_CTX_BYTES);
    MI_CpuCopy8(&ssl->hs_sha1_ctx, &ssl->tmp_sha1_ctx, CPS_SSL_SHA1_CTX_BYTES);
    CPSi_SslFinishedSha1(ssl, rec_buf + 31, 0);
    MI_CpuCopy8(&ssl->tmp_sha1_ctx, &ssl->hs_sha1_ctx, CPS_SSL_SHA1_CTX_BYTES);
    CPSi_SslUpdateHandshakeHashes4(ssl, rec_buf + 11, CPS_SSL_FINISHED_MSG_LEN);
    enc_len = CPSi_SslEncryptRecord(ssl, rec_buf + 6);
    CPSi_TcpSendRaw(rec_buf, enc_len + 6, 0, 0, soc);
    g_CpsFreeFn4(rec_buf);
}
