// FUN_02013454 - readable. matched: src/arm9/FUN_02013454.c
/* Store a 32-bit value into a word array at the specified element index. */
#include "psz_sdk_arm_v4.h"

void NNSi_G2dSetU32Slot(u32 *table, s32 slot_idx, u32 val)
{
    table[slot_idx] = val;
}
