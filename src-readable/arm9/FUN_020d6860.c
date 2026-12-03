// FUN_020d6860 - readable. matched: src/arm9/FUN_020d6860.c
/* Swap two bytes in place during GOA/RC4 stream cipher S-box permutation. */
#include "psz_upper_v1.h"

void GoaCrypt_SwapByte(u8 *lhs, u8 *rhs)
{
    u32 left_val = *lhs;
    u32 right_val = *rhs;
    *lhs = right_val;
    *rhs = left_val;
}
