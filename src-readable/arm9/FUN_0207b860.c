// FUN_0207b860 - readable. matched: src/arm9/FUN_0207b860.c
/* Advance a 64-bit linear congruential generator and scale the upper 32 bits to [0, bound). */
#include <psz_menu_sys.h>

u32 TechLcg_NextRange(TechLcgState *lcg_state, u32 upper_bound)
{
    u64 scaled_val;
    lcg_state->seed = lcg_state->mult * lcg_state->seed + lcg_state->addend;
    if (upper_bound == 0)
        scaled_val = lcg_state->seed;
    else
        scaled_val = Tech_LcgMulHigh(lcg_state->seed, upper_bound);
    return Tech_LcgHigh32(scaled_val);
}
