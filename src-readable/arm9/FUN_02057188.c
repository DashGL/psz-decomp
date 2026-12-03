// FUN_02057188 - readable. matched: src/arm9/FUN_02057188.c
/* Restore saved Slot-2 cartridge ROM wait-state timings in REG_EXMEMCNT. */
#include "psz_nitro_arm_v3.h"

void CTRDGi_RestoreRomCycle(const CtrdgRomCycle *cycle)
{
    HW_REG_EXMEMCNT_VOL = N3_U16((cycle->cycle1 << CTRDG_EXMEM_ROM1_SHIFT) | (HW_REG_EXMEMCNT_VOL & ~CTRDG_EXMEM_ROM1_MASK));
    HW_REG_EXMEMCNT_VOL = N3_U16((cycle->cycle2 << CTRDG_EXMEM_ROM2_SHIFT) | (HW_REG_EXMEMCNT_VOL & ~CTRDG_EXMEM_ROM2_MASK));
}
