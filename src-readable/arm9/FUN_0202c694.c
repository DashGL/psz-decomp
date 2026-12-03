// FUN_0202c694 - readable. matched: src/arm9/FUN_0202c694.c
/* Zero a SHA-1 context and load the standard FIPS 180-1 initial hash values. */
#include <psz_nns_arm_v2.h>

void CPSi_Sha1Init(CpsSha1Context *ctx)
{
    MI_CpuFill8(ctx, 0, CPS_SHA1_CTX_BYTES);
    ctx->state[0] = CPS_SHA1_IV_A;
    ctx->state[1] = CPS_SHA1_IV_B;
    ctx->state[2] = CPS_SHA1_IV_C;
    ctx->state[3] = CPS_SHA1_IV_D;
    ctx->state[4] = CPS_SHA1_IV_E;
}
