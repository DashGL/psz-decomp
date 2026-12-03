// FUN_020d7994 - readable. matched: src/arm9/FUN_020d7994.c
/* Decrypt a byte buffer in place using the GameSpy GOA stream cipher. */
#include "psz_upper_v3.h"

void GoaCrypt_DecryptBuffer(void *cipher_state, u8 *data, s32 length)
{
    s32 idx;
    for (idx = 0; idx < length; idx++)
        data[idx] = GoaCrypt_DecryptByte(cipher_state, data[idx]);
}
