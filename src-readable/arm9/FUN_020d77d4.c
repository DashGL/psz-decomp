// FUN_020d77d4 - readable. matched: src/arm9/FUN_020d77d4.c
/* Draw a pseudo-random byte in [0, limit] for GOA Crypt S-box shuffling. */
#include "psz_upper_v8.h"

u8 Goa_KeyRand(const u8 *cards, u32 limit, const u8 *key, u32 key_len, u8 *state_byte, u32 *key_pos)
{
    u32 attempts;
    u32 mask;
    u32 candidate;
    if (!limit)
        return 0;
    attempts = 0;
    mask = 1;
    while (mask < limit)
        mask = (mask << 1) + 1;
    do {
        u32 key_idx = (*key_pos)++;
        *state_byte = cards[*state_byte] + key[key_idx];
        if (*key_pos >= key_len) {
            *key_pos = 0;
            *state_byte += key_len;
        }
        candidate = *state_byte & mask;
        if (++attempts > GOA_KEYRAND_MAX_TRIES)
            candidate %= limit;
    } while (candidate > limit);
    return UPPER8_TO_U8(candidate);
}
