// FUN_02065dd4 - readable. matched: src/arm9/FUN_02065dd4.c
/* Atomically replace the ARM9 IE interrupt enable mask while briefly gating IME. */
#include <psz_nitro_arm_v2.h>

u32 OS_SetIrqMask(u32 mask)
{
    Vu16 *ime_reg = &HW_REG_IME;
    Vu32 *ie_reg = &HW_REG_IE;
    u32 saved_ime = *ime_reg;
    u32 prev_ie;

    *ime_reg = 0;
    prev_ie = *ie_reg;
    *ie_reg = mask;
    OS_IME_BARRIER(ime_reg);
    *ime_reg = saved_ime;
    return prev_ie;
}
