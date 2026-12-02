// FUN_020c3e90 - readable. matched: src/arm9/FUN_020c3e90.c
/* Hash 32 bytes of DS hardware low-entropy data with SHA-1 into a 64-bit random seed. */
#include <psz_core.h>

u64 PSZ_GenerateRandomSeed64(void)
{
    MATHSHA1Context ctx;
    u32 digest[5];
    u32 entropy[8];

    OS_GetLowEntropyData(entropy);
    MATH_SHA1Init(&ctx);
    MATH_SHA1Update(&ctx, entropy, sizeof(entropy));
    MATH_SHA1GetHash(&ctx, digest);
    {
        u64 hi = digest[1];
        return (hi << 32) | digest[0];
    }
}
