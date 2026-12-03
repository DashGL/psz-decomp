// FUN_0202aaec - readable. matched: src/arm9/FUN_0202aaec.c
/* Generate byte_len non-zero pseudorandom bytes from the SHA-1 SSL entropy pool. */
#include "psz_nns_arm_v4.h"

void CPSi_SslGenerateRandomNonZero(u8 *out_buf, s32 byte_len)
{
    u32 accum;
    u8 sha_out[CPS_SSL_SHA1_DIGEST_BYTES];
    CpsSha1Ctx4 sha_ctx;
    s32 produced, pool_idx;

    if (!g_CpsSslRandSeeded4) {
        g_CpsRngState.seed = g_CpsRngState.mult * g_CpsRngState.seed + g_CpsRngState.add;
        accum = NNS4_U32(g_CpsRngState.seed >> 32);
        CPS_SslAddRandomSeed4(&accum, 4);
    }
    produced = 0;
    pool_idx = CPS_SSL_SHA1_DIGEST_BYTES;
    while (produced < byte_len) {
        u8 next_byte;

        if (pool_idx == CPS_SSL_SHA1_DIGEST_BYTES) {
            OSIntrMode irq_state;
            s32 k;
            u32 carry_val;

            CPSi_Sha1Init4(&sha_ctx);
            irq_state = OS_DisableInterrupts();
            CPSi_Sha1Update(&sha_ctx, g_CpsSslRandPool4, CPS_SSL_SHA1_DIGEST_BYTES);
            CPSi_Sha1FinalSslPad4(&sha_ctx, sha_out);
            carry_val = 1;
            for (k = CPS_SSL_SHA1_DIGEST_BYTES - 1; k >= 0; k--) {
                accum = g_CpsSslRandPool4[k] + sha_out[k] + carry_val;
                g_CpsSslRandPool4[k] = NNS4_U8(accum);
                carry_val = accum >> 8;
            }
            OS_RestoreInterrupts(irq_state);
            pool_idx = 0;
        }
        next_byte = sha_out[pool_idx++];
        if (next_byte)
            out_buf[produced++] = next_byte;
    }
}
