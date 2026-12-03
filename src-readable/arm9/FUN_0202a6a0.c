// FUN_0202a6a0 - readable. matched: src/arm9/FUN_0202a6a0.c
/* Feed a handshake message buffer into both the SSL connection's SHA-1 and MD5 transcripts. */
#include "psz_nns_arm_v3.h"

void CPSi_SslUpdateHandshakeHashes(CpsSslConnection *ssl, const void *msg, s32 msg_len)
{
    CPSi_Sha1Update(ssl->sha1_ctx, msg, msg_len);
    CPSi_Md5Update(ssl->md5_ctx, msg, msg_len);
}
