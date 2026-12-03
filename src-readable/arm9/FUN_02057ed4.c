// FUN_02057ed4 - readable. matched: src/arm9/FUN_02057ed4.c
/* Finalize a SHA-1 context with big-endian bit length padding and emit the 20-byte digest. */
#include "psz_nitro_arm_v5.h"

void MATH_SHA1GetHash(MATHSHA1Context *ctx, void *digest)
{
    s32 byte_pos = N5_S32(N5_SHA1_WORDS(ctx)[7]);
    s32 word_idx = byte_pos >> 2;
    u32 *block_words = N5_SHA1_WORDS(ctx) + 8;
    u32 hash_word;
    u8 *block_bytes;
    u8 *out_bytes = N5_BYTE_PTR(digest);
    if (!(byte_pos & 3))
        block_words[word_idx] = 0;
    block_bytes = N5_BYTE_PTR(N5_SHA1_WORDS(ctx) + 8);
    block_bytes[byte_pos++] = MATH_SHA1_PAD_BYTE;
    while (byte_pos & 3)
        block_bytes[byte_pos++] = 0;
    word_idx++;
    if (N5_S32(N5_SHA1_WORDS(ctx)[7]) >= MATH_SHA1_PAD_THRESHOLD) {
        while (word_idx < 16) {
            block_words[word_idx] = 0;
            word_idx++;
        }
        g_MathSha1ProcessBlock(ctx, block_words, MATH_SHA1_BLOCK_SIZE);
        word_idx = 0;
    }
    while (word_idx < 14) {
        block_words[word_idx] = 0;
        word_idx++;
    }
    hash_word = N5_SHA1_WORDS(ctx)[5];
    block_bytes[63] = N5_U8(hash_word);
    block_bytes[62] = N5_U8(hash_word >> 8);
    block_bytes[61] = N5_U8(hash_word >> 16);
    block_bytes[60] = N5_U8(hash_word >> 24);
    hash_word = N5_SHA1_WORDS(ctx)[6];
    block_bytes[59] = N5_U8(hash_word);
    block_bytes[58] = N5_U8(hash_word >> 8);
    block_bytes[57] = N5_U8(hash_word >> 16);
    block_bytes[56] = N5_U8(hash_word >> 24);
    g_MathSha1ProcessBlock(ctx, block_words, MATH_SHA1_BLOCK_SIZE);
    hash_word = N5_SHA1_WORDS(ctx)[0];
    N5_SHA1_EMIT_BE32(out_bytes, 0, hash_word);
    hash_word = N5_SHA1_WORDS(ctx)[1];
    N5_SHA1_EMIT_BE32(out_bytes, 1, hash_word);
    hash_word = N5_SHA1_WORDS(ctx)[2];
    N5_SHA1_EMIT_BE32(out_bytes, 2, hash_word);
    hash_word = N5_SHA1_WORDS(ctx)[3];
    N5_SHA1_EMIT_BE32(out_bytes, 3, hash_word);
    hash_word = N5_SHA1_WORDS(ctx)[4];
    N5_SHA1_EMIT_BE32(out_bytes, 4, hash_word);
    N5_SHA1_WORDS(ctx)[7] = 0;
    MI_CpuFill32(0, &ctx, 4);
}
