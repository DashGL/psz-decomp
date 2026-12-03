// FUN_02055548 - readable. matched: src/arm9/FUN_02055548.c
/* Locate a peer's payload offset inside a data-sharing buffer using its AID bitmap slot index. */
#include "psz_nitro_arm_v3.h"

u32 WM_GetSharedDataAddress(const WMDataSharingInfo *ds_info, u32 aid_bitmap, u32 base_addr, u32 aid)
{
    u32 lower_mask = (1u << aid) - 1;
    return base_addr + ds_info->data_length * MATH_CountPopulation(aid_bitmap & lower_mask);
}
