// FUN_02061e18 - readable. matched: src/arm9/FUN_02061e18.c
/* Verify that a Multiboot segment load range falls within the permitted DS memory bounds. */
#include "psz_nitro_arm_v3.h"

u32 MBi_CheckSegmentAddressRange(u32 seg_index, u32 load_addr, u32 byte_size)
{
    switch (g_MbSegmentTypes[seg_index]) {
    case MB_SEG_TYPE_HEADER:
        if (load_addr >= HW_MB_HEADER_MIN && load_addr + byte_size <= HW_MB_HEADER_MAX)
            return TRUE;
        break;
    case MB_SEG_TYPE_ARM9:
        if (load_addr >= HW_MAIN_MEM_BASE && load_addr + byte_size <= HW_MB_ARM9_LIMIT)
            return TRUE;
        break;
    case MB_SEG_TYPE_ARM7:
        if (load_addr >= HW_MB_ARM9_LIMIT && load_addr + byte_size <= HW_MB_ARM7_LIMIT)
            return TRUE;
        if (load_addr >= HW_MAIN_MEM_BASE && load_addr + byte_size <= HW_MB_ARM7_LIMIT)
            return TRUE;
        break;
    default:
        return FALSE;
    }
    return FALSE;
}
