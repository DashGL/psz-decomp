// FUN_02073c58 - readable. matched: src/arm9/FUN_02073c58.c
/* Randomly pick one set bit index from a 32-bit mask using the global 64-bit LCG, or -1 if empty. */
#include <psz_action_ui.h>

int ActionUi_PickRandomSetBit(int bitmask)
{
    int set_bits[BITMASK_WIDTH_BITS];

    if (bitmask) {
        u32 bit_count = 0;
        int bit_idx = 0;

        for (; bit_count < BITMASK_WIDTH_BITS && bit_idx < BITMASK_WIDTH_BITS && bitmask; bitmask >>= 1, bit_idx++) {
            if (bitmask & 1) {
                set_bits[bit_count] = bit_idx;
                bit_count++;
            }
        }
        if (bit_count) {
            u64 rng_val = g_BitSelectRngState[1] * g_BitSelectRngState[0] + g_BitSelectRngState[2];

            g_BitSelectRngState[0] = rng_val;
            if (bit_count)
                rng_val = (rng_val >> 32) * bit_count;
            return set_bits[ActionUi_Hi32(rng_val)];
        }
    }
    return -1;
}
