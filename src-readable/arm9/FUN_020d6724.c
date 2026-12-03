// FUN_020d6724 - readable. matched: src/arm9/FUN_020d6724.c
/* Append a valid key identifier (1..254) to a QR2 key buffer if space remains. */
#include "psz_upper_v5.h"

s32 Qr2_KeyBufferAdd(Qr2KeyBuffer *key_buf, s32 key_id)
{
    s32 key_count = key_buf->num_keys;
    if (key_count >= QR2_KEY_LIST_MAX)
        return 0;
    if (key_id < QR2_KEY_VALUE_MIN || key_id > QR2_KEY_VALUE_MAX)
        return 0;
    key_buf->num_keys = UPPER5_TO_U32(key_count) + 1;
    key_buf->keys[UPPER5_TO_U32(key_count)] = key_id;
    return 1;
}
