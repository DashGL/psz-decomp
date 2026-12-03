// FUN_02065e60 - readable. matched: src/arm9/FUN_02065e60.c
/* Atomically acknowledge pending ARM9 IF interrupt request bits and return the prior flags. */
#include <psz_nitro_arm_v2.h>

u32 OS_ResetRequestIrqMask(u32 mask)
{
    Vu16 *ime_reg = &HW_REG_IME;
    Vu32 *if_reg = &HW_REG_IF;
    u32 saved_ime = *ime_reg;
    u32 prev_if;

    *ime_reg = 0;
    prev_if = *if_reg;
    *if_reg = mask;
    OS_IME_BARRIER(ime_reg);
    *ime_reg = saved_ime;
    return prev_if;
}
