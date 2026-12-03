// FUN_02057140 - readable. matched: src/arm9/FUN_02057140.c
/* Save current GBA slot ROM access cycle timings from REG_EXMEMCNT and switch to slowest cycles. */
#include "psz_nitro_arm_v4.h"

void CTRDGi_ChangeLatestAccessCycle(CtrdgAccessCycle *prev_cycle)
{
    Vu16 *exmem = &HW_REG_EXMEMCNT_VOL;
    prev_cycle->rom_1st = (*exmem & CTRDG_EXMEM_ROM1_MASK) >> CTRDG_EXMEM_ROM1_SHIFT;
    prev_cycle->rom_2nd = (*exmem & CTRDG_EXMEM_ROM2_MASK) >> CTRDG_EXMEM_ROM2_SHIFT;
    *exmem = (*exmem & CTRDG_EXMEM_ROM1_CLEAR_MASK) | CTRDG_EXMEM_ROM1_MASK;
    *exmem = *exmem & CTRDG_EXMEM_ROM2_CLEAR_MASK;
}
