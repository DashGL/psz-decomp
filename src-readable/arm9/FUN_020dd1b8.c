// FUN_020dd1b8 - readable. matched: src/arm9/FUN_020dd1b8.c
/* Validate and pack a bitfield value into a DWC account header word at the given shift and mask. */
#include "psz_upper_v3.h"

s32 DwcAcc_SetBitField(DwcAccFriendData *record, u32 field_val, u32 bit_shift, u32 bit_mask)
{
    if (field_val & ~bit_mask)
        return 0;
    record->id_header = (record->id_header & ~(bit_mask << bit_shift)) | (field_val << bit_shift);
    return 1;
}
