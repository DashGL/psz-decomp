// FUN_020d7848 - readable. matched: src/arm9/FUN_020d7848.c
/* Initialize a GOA stream cipher state with default prime registers and descending S-box. */
#include "psz_upper_v5.h"

void GoaCrypt_InitDefaultState(GoaCryptState *state)
{
    s32 card_idx, card_val;
    state->rotor = GOA_INIT_ROTOR;
    state->ratchet = GOA_INIT_RATCHET;
    state->avalanche = GOA_INIT_AVALANCHE;
    state->last_plain = GOA_INIT_LAST_PLAIN;
    state->last_cipher = GOA_INIT_LAST_CIPHER;
    card_val = GOA_SBOX_SIZE - 1;
    for (card_idx = 0; card_idx < GOA_SBOX_SIZE; card_idx++) {
        state->cards[card_idx] = card_val;
        card_val--;
    }
}
