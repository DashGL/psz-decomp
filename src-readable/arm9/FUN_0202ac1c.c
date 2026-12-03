// FUN_0202ac1c - readable. matched: src/arm9/FUN_0202ac1c.c
/* Mix caller-supplied entropy into the global 20-byte SSL PRNG seed pool using SHA-1. */
#include "psz_nns_arm_v3.h"

void CPS_SslAddRandomSeed(const void *entropy, s32 byte_len)
{
    u8 sha1_ctx[CPS_SHA1_CTX_SIZE];
    OSIntrMode irq;

    CPSi_Sha1Init(sha1_ctx);
    irq = OS_DisableInterrupts();
    CPSi_Sha1Update(sha1_ctx, g_CpsSslRandPool, CPS_SHA1_DIGEST_SIZE);
    CPSi_Sha1Update(sha1_ctx, entropy, byte_len);
    CPSi_Sha1Final(sha1_ctx, g_CpsSslRandPool);
    OS_RestoreInterrupts(irq);
    g_CpsSslRandSeeded = 1;
}
