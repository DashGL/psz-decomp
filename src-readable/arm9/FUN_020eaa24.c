// FUN_020eaa24 - readable. matched: src/arm9/FUN_020eaa24.c
/* Zero a 256-byte NVRAM Wi-Fi AP configuration slot and mark it unused. */
#include "psz_upper_v6.h"

void DwcConfig_ClearApSlot(DwcNvramApSlot *slots, s32 slot_index)
{
    Upper6_CpuFill16(0, &slots[slot_index], DWC_NVRAM_BLOCK_SIZE);
    slots[slot_index].ap_type = DWC_NVRAM_AP_UNUSED_MARKER;
}
