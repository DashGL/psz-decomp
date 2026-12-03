// FUN_0205797c - readable. matched: src/arm9/FUN_0205797c.c
/* Run the 64-step RFC 1321 MD5 compression function on a 16-word message block in state[6..21]. */
#include "psz_arm_tail_v1.h"

void MATHi_MD5Transform(u32 *state)
{
    const u32 *msg_idx;
    u32 acc_a, acc_b, acc_c, acc_d;
    u32 *words = state + 6;
    const u32 *sin_tbl = g_MathMd5SinTable;
    const u32 *word_ptr = words;
    int round;

    acc_a = state[0];
    acc_b = state[1];
    acc_c = state[2];
    acc_d = state[3];
    for (round = 0; round < 4; round++) {
        AT1_MD5_STEP(At1_Md5F, acc_a, acc_b, acc_c, acc_d, *word_ptr++, *sin_tbl++, 7);
        AT1_MD5_STEP(At1_Md5F, acc_d, acc_a, acc_b, acc_c, *word_ptr++, *sin_tbl++, 12);
        AT1_MD5_STEP(At1_Md5F, acc_c, acc_d, acc_a, acc_b, *word_ptr++, *sin_tbl++, 17);
        AT1_MD5_STEP(At1_Md5F, acc_b, acc_c, acc_d, acc_a, *word_ptr++, *sin_tbl++, 22);
    }
    msg_idx = g_MathMd5IndexTable;
    for (round = 0; round < 4; round++) {
        AT1_MD5_STEP(At1_Md5G, acc_a, acc_b, acc_c, acc_d, words[*msg_idx++], *sin_tbl++, 5);
        AT1_MD5_STEP(At1_Md5G, acc_d, acc_a, acc_b, acc_c, words[*msg_idx++], *sin_tbl++, 9);
        AT1_MD5_STEP(At1_Md5G, acc_c, acc_d, acc_a, acc_b, words[*msg_idx++], *sin_tbl++, 14);
        AT1_MD5_STEP(At1_Md5G, acc_b, acc_c, acc_d, acc_a, words[*msg_idx++], *sin_tbl++, 20);
    }
    for (round = 0; round < 4; round++) {
        AT1_MD5_STEP(At1_Md5H, acc_a, acc_b, acc_c, acc_d, words[*msg_idx++], *sin_tbl++, 4);
        AT1_MD5_STEP(At1_Md5H, acc_d, acc_a, acc_b, acc_c, words[*msg_idx++], *sin_tbl++, 11);
        AT1_MD5_STEP(At1_Md5H, acc_c, acc_d, acc_a, acc_b, words[*msg_idx++], *sin_tbl++, 16);
        AT1_MD5_STEP(At1_Md5H, acc_b, acc_c, acc_d, acc_a, words[*msg_idx++], *sin_tbl++, 23);
    }
    for (round = 0; round < 4; round++) {
        AT1_MD5_STEP(At1_Md5I, acc_a, acc_b, acc_c, acc_d, words[*msg_idx++], *sin_tbl++, 6);
        AT1_MD5_STEP(At1_Md5I, acc_d, acc_a, acc_b, acc_c, words[*msg_idx++], *sin_tbl++, 10);
        AT1_MD5_STEP(At1_Md5I, acc_c, acc_d, acc_a, acc_b, words[*msg_idx++], *sin_tbl++, 15);
        AT1_MD5_STEP(At1_Md5I, acc_b, acc_c, acc_d, acc_a, words[*msg_idx++], *sin_tbl++, 21);
    }
    state[0] += acc_a;
    state[1] += acc_b;
    state[2] += acc_c;
    state[3] += acc_d;
}
