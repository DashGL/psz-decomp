// FUN_020d52c8 - readable. matched: src/arm9/FUN_020d52c8.c
/* Normalize a GT2 message pointer and length, substituting empty string or strlen+1. */
#include "psz_upper_v5.h"

void Gti2_NormalizeMessageArgs(const char **msg_ptr, s32 *len_ptr)
{
    const char *msg_str = *msg_ptr;
    if (!msg_str) {
        *msg_ptr = g_Gti2EmptyString;
        *len_ptr = 0;
        return;
    }
    if (*len_ptr == -1)
        *len_ptr = Upper5_StrLen(msg_str) + 1;
}
