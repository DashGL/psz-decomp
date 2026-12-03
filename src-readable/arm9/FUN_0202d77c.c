// FUN_0202d77c - readable. matched: src/arm9/FUN_0202d77c.c
/* Forward MD5 digest finalization to NitroSDK MATH_MD5GetHash. */
#include <psz_nns_arm_v2.h>

void CPS_MathMd5GetHash(void *digest, void *ctx)
{
    MATH_MD5GetHash(digest, ctx);
}
