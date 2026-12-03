// FUN_020e0b68 - readable. matched: src/arm9/FUN_020e0b68.c
/* Advance the 64-bit LCG PRNG, seeding lazily from MAC address and OS tick. */
#include "psz_upper_v6.h"

u32 DwcCommon_GetRandom(u32 upper_bound)
{
    if (g_DwcRngState.state == 0 && g_DwcRngState.mul == 0 && g_DwcRngState.add == 0) {
        u64 init_seed;
        Upper6_OsGetMacAddress(&init_seed);
        init_seed = ((init_seed >> 24) & DWC_RNG_SEED_MASK) | (Upper6_OsGetTick() << 24);
        g_DwcRngSeedWord = init_seed;
        g_DwcRngState.mul = DWC_RNG_LCG_MUL;
        g_DwcRngState.add = DWC_RNG_LCG_ADD;
    }
    g_DwcRngState.state = g_DwcRngState.mul * g_DwcRngState.state + g_DwcRngState.add;
    if (upper_bound == 0)
        return UPPER6_TO_U32(g_DwcRngState.state >> 32);
    return UPPER6_TO_U32(((g_DwcRngState.state >> 32) * UPPER6_TO_U64(upper_bound)) >> 32);
}
