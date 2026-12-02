// FUN_020a1544 - readable. matched: src/arm9/FUN_020a1544.c
/* Set the 3-bit play-record clear bit corresponding to difficulty category 8, 9, or 10. */
#include <psz_hud_sys.h>

void PlayRecord_SetClearBit(PlayRecordClearFlags *flags, int category_id)
{
    u32 bit_pos;

    switch (category_id) {
    case 8:
        bit_pos = 0;
        break;
    case 9:
        bit_pos = 1;
        break;
    case 10:
        bit_pos = 2;
        break;
    default:
        return;
    }
    flags->clear_bits = Hud_NarrowU16(flags->clear_bits | (1u << bit_pos));
}
