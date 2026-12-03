// FUN_020d7900 - readable. matched: src/arm9/FUN_020d7900.c
/* Encrypt one plaintext byte with the GOA Crypt state and advance its permutation. */
#include "psz_upper_v8.h"

u32 Goa_EncryptByte(GoaCryptState *state, u32 input)
{
    u32 prev_rotor = state->rotor;
    state->rotor = UPPER8_TO_U8(prev_rotor + 1);
    state->ratchet = UPPER8_TO_U8(state->ratchet + state->cards[prev_rotor]);
    u32 saved_card = state->cards[state->last_cipher];
    u32 idx_a = state->last_cipher;
    u32 idx_b = state->ratchet;
    state->cards[idx_a] = state->cards[idx_b];
    idx_a = state->last_plain;
    u32 val = state->cards[idx_a];
    idx_b = state->ratchet;
    state->cards[idx_b] = UPPER8_TO_U8(val);
    idx_a = state->rotor;
    val = state->cards[idx_a];
    idx_b = state->last_plain;
    state->cards[idx_b] = UPPER8_TO_U8(val);
    idx_a = state->rotor;
    state->cards[idx_a] = UPPER8_TO_U8(saved_card);
    state->avalanche = UPPER8_TO_U8(state->avalanche + state->cards[saved_card]);
    idx_a = state->avalanche;
    idx_b = state->last_plain;
    val = state->cards[idx_a];
    u32 idx_c = state->rotor;
    u32 cipher_card = state->cards[idx_b];
    val = (val + state->cards[idx_c]) & 0xff;
    u32 out_byte = input ^ state->cards[val];
    idx_a = state->ratchet;
    val = state->cards[idx_a];
    idx_b = state->last_cipher;
    val = (val + (state->cards[idx_b] + cipher_card)) & 0xff;
    val = state->cards[val];
    out_byte ^= state->cards[val];
    state->last_plain = UPPER8_TO_U8(out_byte);
    state->last_cipher = UPPER8_TO_U8(input);
    return state->last_plain;
}
