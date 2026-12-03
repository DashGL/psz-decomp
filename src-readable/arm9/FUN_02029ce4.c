// FUN_02029ce4 - readable. matched: src/arm9/FUN_02029ce4.c
/* Derive the 48-byte SSLv3 master secret into ssl->master_secret from labels "A", "BB", "CCC". */
#include "psz_nns_arm_v3.h"

void CPSi_SslDeriveMasterSecret(CpsSslConnection *ssl)
{
    u8 secret_buf[CPS_SSL_MASTER_SECRET_LEN];

    CPSi_SslMasterHashBlock(secret_buf, k_SslMasterLabelA, ssl);
    CPSi_SslMasterHashBlock(NNS3_SSL_DIGEST_SLOT(secret_buf, 1), k_SslMasterLabelBB, ssl);
    CPSi_SslMasterHashBlock(NNS3_SSL_DIGEST_SLOT(secret_buf, 2), k_SslMasterLabelCCC, ssl);
    MI_CpuCopy8(secret_buf, ssl->master_secret, CPS_SSL_MASTER_SECRET_LEN);
}
