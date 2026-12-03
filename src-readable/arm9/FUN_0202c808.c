// FUN_0202c808 - readable. matched: src/arm9/FUN_0202c808.c
/* Feed 44 zero padding bytes into a SHA-1 context and output the 20-byte digest. */
#include <psz_nns_arm_v2.h>

void CPSi_Sha1FinalSslPad(CpsSha1Context *ctx, void *out_digest)
{
    CPSi_Sha1Update(ctx, k_Sha1SslPadding + 1, CPS_SHA1_SSL_PAD_BYTES);
    CPSi_Sha1EncodeBE32(out_digest, ctx->state, CPS_SHA1_DIGEST_BYTES);
}
