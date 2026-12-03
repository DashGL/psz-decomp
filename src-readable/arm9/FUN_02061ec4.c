// FUN_02061ec4 - readable. matched: src/arm9/FUN_02061ec4.c
/* Validate that a Multiboot segment's destination address and size lie within allowed RAM bounds. */
#include "psz_nitro_arm_v5.h"

s32 MBi_CheckSegmentAddr(s32 seg_idx, u32 addr, u32 size)
{
    switch (g_MbSegmentTypeTable[seg_idx]) {
    case 0:
    case 2:
        return MBi_CheckSegmentAddrPrimary(seg_idx, addr, size);
    case 1:
        if (addr >= MB_MAIN_RAM_START && addr < MB_MAIN_RAM_END) {
            u32 end_addr = addr + size;
            if (addr < MB_MAIN_RAM_BOUNDARY) {
                if (end_addr > MB_MAIN_RAM_BOUNDARY)
                    return 0;
            }
            addr = end_addr;
            if (addr <= MB_MAIN_RAM_BOUNDARY)
                return 1;
            if (addr < MB_MAIN_RAM_END && size <= MB_MAIN_RAM_HIGH_MAX_SIZE)
                return 1;
            return 0;
        }
        if (addr >= MB_ARM7_WRAM_START && addr < MB_ARM7_WRAM_END) {
            addr += size;
            return N5_BOOL(addr <= MB_ARM7_WRAM_END);
        }
        break;
    default:
        return 0;
    }
    return 0;
}
