// FUN_0202b9b8 - readable. matched: src/arm9/FUN_0202b9b8.c
/* Execute the 64-round MD5 compression function on one 64-byte block and accumulate into state. */
#include "psz_nns_arm_v4.h"

void CPSi_Md5Transform(u32 *state, const void *block_data)
{
    u32 block_words[16];
    u32 st_a = state[0], st_b = state[1], st_c = state[2], st_d = state[3];
    s32 step_idx, quad_idx;

    CPSi_Md5CopyBlock4(block_words, block_data, CPS_MD5_BLOCK_BYTES);

    step_idx = 0;

    for (quad_idx = 0; quad_idx < 4; quad_idx++) {
        NNS4_MD5_STEP(NNS4_MD5_F, st_a, st_b, st_c, st_d, step_idx, 7);
        NNS4_MD5_STEP(NNS4_MD5_F, st_d, st_a, st_b, st_c, step_idx + 1, 12);
        NNS4_MD5_STEP(NNS4_MD5_F, st_c, st_d, st_a, st_b, step_idx + 2, 17);
        NNS4_MD5_STEP(NNS4_MD5_F, st_b, st_c, st_d, st_a, step_idx + 3, 22);
        step_idx += 4;
    }
    for (quad_idx = 0; quad_idx < 4; quad_idx++) {
        NNS4_MD5_STEP(NNS4_MD5_G, st_a, st_b, st_c, st_d, step_idx, 5);
        NNS4_MD5_STEP(NNS4_MD5_G, st_d, st_a, st_b, st_c, step_idx + 1, 9);
        NNS4_MD5_STEP(NNS4_MD5_G, st_c, st_d, st_a, st_b, step_idx + 2, 14);
        NNS4_MD5_STEP(NNS4_MD5_G, st_b, st_c, st_d, st_a, step_idx + 3, 20);
        step_idx += 4;
    }
    for (quad_idx = 0; quad_idx < 4; quad_idx++) {
        NNS4_MD5_STEP(NNS4_MD5_H, st_a, st_b, st_c, st_d, step_idx, 4);
        NNS4_MD5_STEP(NNS4_MD5_H, st_d, st_a, st_b, st_c, step_idx + 1, 11);
        NNS4_MD5_STEP(NNS4_MD5_H, st_c, st_d, st_a, st_b, step_idx + 2, 16);
        NNS4_MD5_STEP(NNS4_MD5_H, st_b, st_c, st_d, st_a, step_idx + 3, 23);
        step_idx += 4;
    }
    for (quad_idx = 0; quad_idx < 4; quad_idx++) {
        NNS4_MD5_STEP(NNS4_MD5_I, st_a, st_b, st_c, st_d, step_idx, 6);
        NNS4_MD5_STEP(NNS4_MD5_I, st_d, st_a, st_b, st_c, step_idx + 1, 10);
        NNS4_MD5_STEP(NNS4_MD5_I, st_c, st_d, st_a, st_b, step_idx + 2, 15);
        NNS4_MD5_STEP(NNS4_MD5_I, st_b, st_c, st_d, st_a, step_idx + 3, 21);
        step_idx += 4;
    }

    state[0] += st_a;
    state[1] += st_b;
    state[2] += st_c;
    state[3] += st_d;
}
