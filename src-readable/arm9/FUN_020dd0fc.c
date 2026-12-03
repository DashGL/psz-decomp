// FUN_020dd0fc - readable. matched: src/arm9/FUN_020dd0fc.c
/* Return 1 if all 10 bytes of a DWC account string are printable ASCII (0x20..0x7e). */
#include "psz_upper_v3.h"

s32 DwcAcc_IsPrintableAscii10(const u8 *str_bytes)
{
    s32 idx;
    for (idx = 0; idx < DWC_ACC_ASCII_CHECK_LEN; idx++)
        if (str_bytes[idx] < DWC_ACC_ASCII_MIN || str_bytes[idx] > DWC_ACC_ASCII_MAX)
            return 0;
    return 1;
}
