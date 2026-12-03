// FUN_020dd2d0 - readable. matched: src/arm9/FUN_020dd2d0.c
/* Write the 21-bit flags field into bits 11..31 of a DWC account record's header word. */
#include "psz_upper_v3.h"

u32 DwcAcc_SetFlags(DwcAccFriendData *record, u32 flags_val)
{
    return DwcAcc_SetBitField(record, flags_val, DWC_ACC_FLAGS_SHIFT, DWC_ACC_FLAGS_MASK);
}
