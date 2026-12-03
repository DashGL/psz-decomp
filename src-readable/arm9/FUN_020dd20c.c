// FUN_020dd20c - readable. matched: src/arm9/FUN_020dd20c.c
/* Store the 43-bit DWC user ID across a record's header bitfield and low 32-bit word. */
#include "psz_upper_v3.h"

u32 DwcAcc_SetUserId(DwcAccFriendData *record, u32 low_word, u32 high_bits)
{
    u32 updated = DwcAcc_SetBitField(record, high_bits, DWC_ACC_USERID_HI_SHIFT, DWC_ACC_USERID_HI_MASK);
    record->low = low_word;
    return updated;
}
