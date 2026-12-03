// FUN_0202d770 - readable. matched: src/arm9/FUN_0202d770.c
/* Forward MD5 stream update to NitroSDK MATH_MD5Update. */
#include <psz_nns_arm_v2.h>

void CPS_MathMd5Update(void *ctx, const void *data, u32 byte_len)
{
    MATH_MD5Update(ctx, data, byte_len);
}
