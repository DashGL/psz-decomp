// FUN_020ea9cc - readable. matched: src/arm9/FUN_020ea9cc.c
/* Initialize a 1KB default Wi-Fi config block with empty AP slots and user ID. */
#include "psz_upper_v6.h"

s32 DwcConfig_InitDefaultBlock(DwcNvramApSlot *slots)
{
    DwcNvramUserId user_id;
    s32 slot_idx;
    DwcNvramApSlot *cursor;
    Upper6_CpuFill16(0, slots, DWC_NVRAM_BLOCK_SIZE * DWC_NVRAM_BLOCK_COUNT);
    for (slot_idx = 0, cursor = slots; slot_idx < DWC_NVRAM_AP_SLOT_COUNT; slot_idx++, cursor++)
        cursor->ap_type = DWC_NVRAM_AP_UNUSED_MARKER;
    Upper6_DwcNvram_LoadUserIdRaw(&user_id);
    {
        u8 *packed_id = DwcNvram_PackUserId(&user_id);
        for (slot_idx = 0; slot_idx < DWC_NVRAM_USERID_COPIES; slot_idx++) {
            MI_CpuCopy8(packed_id, slots->user_id_packed, DWC_NVRAM_USERID_PACKED_LEN);
            slots++;
        }
    }
    return 0;
}
