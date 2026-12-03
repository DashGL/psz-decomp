// FUN_0202c00c - readable. matched: src/arm9/FUN_0202c00c.c
/* Execute the 80-round SHA-1 block compression function on a 64-byte input block for CPS SSL/TLS. */
#include "psz_arm_tail_v1.h"

void CPSi_Sha1Transform(u32 *state, const void *input)
{
    u32 acc_a = state[0];
    u32 acc_b = state[1];
    u32 acc_c = state[2];
    u32 acc_d = state[3];
    u32 acc_e = state[4];
    u32 words[16];
    int slot;
    int round;

    CPSi_Sha1LoadBlock(words, input, 64);

    slot = 0;

    for (round = 0; round < 3; round++) {
        AT1_SHA1_STEP(AT1_SHA1_CH, acc_a, acc_b, acc_c, acc_d, acc_e, words[slot], 0x5a827999u);
        AT1_SHA1_STEP(AT1_SHA1_CH, acc_e, acc_a, acc_b, acc_c, acc_d, words[slot + 1], 0x5a827999u);
        AT1_SHA1_STEP(AT1_SHA1_CH, acc_d, acc_e, acc_a, acc_b, acc_c, words[slot + 2], 0x5a827999u);
        AT1_SHA1_STEP(AT1_SHA1_CH, acc_c, acc_d, acc_e, acc_a, acc_b, words[slot + 3], 0x5a827999u);
        AT1_SHA1_STEP(AT1_SHA1_CH, acc_b, acc_c, acc_d, acc_e, acc_a, words[slot + 4], 0x5a827999u);
        slot += 5;
    }
    AT1_SHA1_STEP(AT1_SHA1_CH, acc_a, acc_b, acc_c, acc_d, acc_e, words[15], 0x5a827999u);
    AT1_SHA1_STEP(AT1_SHA1_CH, acc_e, acc_a, acc_b, acc_c, acc_d, CPSi_Sha1ExpandWord(0, words), 0x5a827999u);
    AT1_SHA1_STEP(AT1_SHA1_CH, acc_d, acc_e, acc_a, acc_b, acc_c, CPSi_Sha1ExpandWord(1, words), 0x5a827999u);
    AT1_SHA1_STEP(AT1_SHA1_CH, acc_c, acc_d, acc_e, acc_a, acc_b, CPSi_Sha1ExpandWord(2, words), 0x5a827999u);
    AT1_SHA1_STEP(AT1_SHA1_CH, acc_b, acc_c, acc_d, acc_e, acc_a, CPSi_Sha1ExpandWord(3, words), 0x5a827999u);

    slot = 4;
    for (round = 0; round < 4; round++) {
        AT1_SHA1_STEP(AT1_SHA1_XOR, acc_a, acc_b, acc_c, acc_d, acc_e, CPSi_Sha1ExpandWord(slot, words), 0x6ed9eba1u);
        AT1_SHA1_STEP(AT1_SHA1_XOR, acc_e, acc_a, acc_b, acc_c, acc_d, CPSi_Sha1ExpandWord(slot + 1, words), 0x6ed9eba1u);
        slot = (slot + 2) & 15;
        AT1_SHA1_STEP(AT1_SHA1_XOR, acc_d, acc_e, acc_a, acc_b, acc_c, CPSi_Sha1ExpandWord(slot, words), 0x6ed9eba1u);
        AT1_SHA1_STEP(AT1_SHA1_XOR, acc_c, acc_d, acc_e, acc_a, acc_b, CPSi_Sha1ExpandWord(slot + 1, words), 0x6ed9eba1u);
        AT1_SHA1_STEP(AT1_SHA1_XOR, acc_b, acc_c, acc_d, acc_e, acc_a, CPSi_Sha1ExpandWord(slot + 2, words), 0x6ed9eba1u);
        slot += 3;
    }

    for (round = 0; round < 4; round++) {
        AT1_SHA1_STEP(AT1_SHA1_MAJ, acc_a, acc_b, acc_c, acc_d, acc_e, CPSi_Sha1ExpandWord(slot, words), 0x8f1bbcdcu);
        AT1_SHA1_STEP(AT1_SHA1_MAJ, acc_e, acc_a, acc_b, acc_c, acc_d, CPSi_Sha1ExpandWord(slot + 1, words), 0x8f1bbcdcu);
        AT1_SHA1_STEP(AT1_SHA1_MAJ, acc_d, acc_e, acc_a, acc_b, acc_c, CPSi_Sha1ExpandWord(slot + 2, words), 0x8f1bbcdcu);
        slot = (slot + 3) & 15;
        AT1_SHA1_STEP(AT1_SHA1_MAJ, acc_c, acc_d, acc_e, acc_a, acc_b, CPSi_Sha1ExpandWord(slot, words), 0x8f1bbcdcu);
        AT1_SHA1_STEP(AT1_SHA1_MAJ, acc_b, acc_c, acc_d, acc_e, acc_a, CPSi_Sha1ExpandWord(slot + 1, words), 0x8f1bbcdcu);
        slot += 2;
    }

    for (round = 0; round < 4; round++) {
        AT1_SHA1_STEP(AT1_SHA1_XOR, acc_a, acc_b, acc_c, acc_d, acc_e, CPSi_Sha1ExpandWord(slot, words), 0xca62c1d6u);
        AT1_SHA1_STEP(AT1_SHA1_XOR, acc_e, acc_a, acc_b, acc_c, acc_d, CPSi_Sha1ExpandWord(slot + 1, words), 0xca62c1d6u);
        AT1_SHA1_STEP(AT1_SHA1_XOR, acc_d, acc_e, acc_a, acc_b, acc_c, CPSi_Sha1ExpandWord(slot + 2, words), 0xca62c1d6u);
        AT1_SHA1_STEP(AT1_SHA1_XOR, acc_c, acc_d, acc_e, acc_a, acc_b, CPSi_Sha1ExpandWord(slot + 3, words), 0xca62c1d6u);
        slot = (slot + 4) & 15;
        AT1_SHA1_STEP(AT1_SHA1_XOR, acc_b, acc_c, acc_d, acc_e, acc_a, CPSi_Sha1ExpandWord(slot, words), 0xca62c1d6u);
        slot += 1;
    }

    state[0] += acc_a;
    state[1] += acc_b;
    state[2] += acc_c;
    state[3] += acc_d;
    state[4] += acc_e;
}
