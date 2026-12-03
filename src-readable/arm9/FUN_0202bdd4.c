// FUN_0202bdd4 - readable. matched: src/arm9/FUN_0202bdd4.c
/* Zero an MD5 context and load the standard RFC 1321 initial hash values. */
#include <psz_nns_arm_v2.h>

void CPSi_Md5Init(CpsMd5Context *ctx)
{
    MI_CpuFill8(ctx, 0, CPS_MD5_CTX_BYTES);
    ctx->state[0] = CPS_MD5_IV_A;
    ctx->state[1] = CPS_MD5_IV_B;
    ctx->state[2] = CPS_MD5_IV_C;
    ctx->state[3] = CPS_MD5_IV_D;
}
