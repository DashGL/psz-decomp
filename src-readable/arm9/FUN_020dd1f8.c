// FUN_020dd1f8 - readable. matched: src/arm9/FUN_020dd1f8.c
/* Combine the high and low 32-bit words of a DWC account record into a 64-bit friend key. */
#include "psz_upper_v3.h"

u64 DwcAcc_GetFriendKeyRaw(const DwcAccFriendData *record)
{
    return (UPPER_TO_U64(record->high) << 32) | record->low;
}
