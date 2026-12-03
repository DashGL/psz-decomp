// FUN_020685d0 - readable. matched: src/arm9/FUN_020685d0.c
/* Release exclusive locks on VRAM banks matching bank_mask that are owned by lock_id. */
#include <psz_nitro_arm_v2.h>

void OS_UnlockVram(u32 bank_mask, s32 lock_id)
{
    u32 active_mask;
    OSIntrMode prev_irq = OS_DisableInterrupts();

    active_mask = bank_mask & g_OSVramExclusiveMask & OS_VRAM_BANK_MASK;
    while (1) {
        s32 bank_bit = OS_CLZ_TOP_BIT - NITRO_S32(MATH_CountLeadingZeros(active_mask));
        u32 clear_mask;

        if (bank_bit < 0)
            break;

        clear_mask = ~(1u << bank_bit);
        active_mask &= clear_mask;
        if (g_OSVramExclusiveOwners[bank_bit] == lock_id) {
            g_OSVramExclusiveOwners[bank_bit] = 0;
            g_OSVramExclusiveMask &= clear_mask;
        }
    }
    OS_RestoreInterrupts(prev_irq);
}
