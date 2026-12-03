// FUN_02058164 - readable. matched: src/arm9/FUN_02058164.c
/* Compute an RFC 2104 HMAC digest using caller-supplied hash callbacks (initialize, update, finalize). */
#include "psz_arm_tail_v1.h"

void AT1_MATHi_CalcHMAC(void *out, const void *message, int message_size, const u8 *key, int key_size, At1MathHmacDesc *desc)
{
    u8 hashed_key[64], inner_pad[64], outer_pad[64];
    int idx;

    if (!out || !message || !message_size || !key || !key_size || !desc)
        return;
    if (key_size > desc->block_size) {
        desc->initialize(desc->context);
        desc->update(desc->context, key, key_size);
        desc->finalize(desc->context, hashed_key);
        key_size = desc->digest_size;
        key = hashed_key;
    }
    for (idx = 0; idx < key_size; idx++)
        inner_pad[idx] = key[idx] ^ 0x36;
    for (; idx < desc->block_size; idx++)
        inner_pad[idx] = 0x36;
    desc->initialize(desc->context);
    desc->update(desc->context, inner_pad, desc->block_size);
    desc->update(desc->context, message, message_size);
    desc->finalize(desc->context, desc->digest);
    for (idx = 0; idx < key_size; idx++)
        outer_pad[idx] = key[idx] ^ 0x5c;
    for (; idx < desc->block_size; idx++)
        outer_pad[idx] = 0x5c;
    desc->initialize(desc->context);
    desc->update(desc->context, outer_pad, desc->block_size);
    desc->update(desc->context, desc->digest, desc->digest_size);
    desc->finalize(desc->context, out);
}
