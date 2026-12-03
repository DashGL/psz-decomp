// FUN_020644dc - readable. matched: src/arm9/FUN_020644dc.c
/* Pack the four non-zero Multiboot child state bitmap indicators into a 4-bit mask. */
#include "psz_nitro_arm_v3.h"

u8 MBi_GetChildBitmapMask(void)
{
    MBCommCommon *comm = g_MbCommCommon;
    u32 bit1 = N3_SEL_FLAG(comm->child_bmp_1, 2u);
    u32 bit0 = N3_SEL_FLAG(comm->child_bmp_0, 1u);
    u32 bit2 = N3_SEL_FLAG(comm->child_bmp_2, 4u);
    u32 bit3 = N3_SEL_FLAG(comm->child_bmp_3, 8u);
    return N3_U8(bit3 | (bit2 | (bit0 | bit1)));
}
