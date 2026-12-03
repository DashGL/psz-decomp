// FUN_0205a4c8 - readable. matched: src/arm9/FUN_0205a4c8.c
/* Invalidate instruction and data caches across a loaded overlay and zero its BSS section. */
#include "psz_nitro_arm_v4.h"

void FSi_ClearOverlayBss(FSOverlayInfoDetail *ov_info)
{
    u8 *ram_start = ov_info->ram_address;
    u32 text_size = ov_info->ram_size;
    u32 total_size = text_size + ov_info->bss_size;
    IC_InvalidateRange(ram_start, total_size);
    DC_InvalidateRange(ram_start, total_size);
    MI_CpuFill8(N4_ADDR_ADD(ram_start, text_size), 0, total_size - text_size);
}
