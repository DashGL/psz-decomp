// FUN_020d7884 - readable. matched: src/arm9/FUN_020d7884.c
/* Initialize a GOA Crypt cipher state by key-shuffling the 256-byte card permutation. */
#include "psz_upper_v8.h"

void Goa_CryptInit(GoaCryptState *state, const u8 *key, u32 key_len)
{
    u8 rand_byte;
    u32 key_pos;
    s32 idx;
    if (key_len < 1) {
        Goa_CryptInitDefault(state, key, key_len);
        return;
    }
    for (idx = 0; idx < GOA_SBOX_SIZE; idx++)
        state->cards[idx] = idx;
    key_pos = 0;
    rand_byte = 0;
    for (idx = GOA_SBOX_SIZE - 1; idx >= 0; idx--) {
        s32 swap_pos = Goa_KeyRand(state->cards, idx, key, key_len, &rand_byte, &key_pos);
        u8 saved = state->cards[idx];
        state->cards[idx] = state->cards[swap_pos];
        state->cards[swap_pos] = saved;
    }
    state->rotor = state->cards[1];
    state->ratchet = state->cards[3];
    state->avalanche = state->cards[5];
    state->last_plain = state->cards[7];
    state->last_cipher = state->cards[rand_byte];
    rand_byte = 0;
    key_pos = 0;
}
