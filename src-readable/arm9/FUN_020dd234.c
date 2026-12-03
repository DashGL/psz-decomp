// FUN_020dd234 - readable. matched: src/arm9/FUN_020dd234.c
/* Extract the 21-bit flag field (bits 11..31) from a DWC account header word. */
#include "psz_upper_v1.h"

u32 DwcAcc_GetFlagBits(const DwcAccData *acc)
{
    return (acc->id_header >> DWC_ACC_FLAG_SHIFT) & DWC_ACC_FLAG_MASK;
}
