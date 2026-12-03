// FUN_020644b4 - readable. matched: src/arm9/FUN_020644b4.c
/* Return the current Multiboot common state word. */
#include "psz_nitro_arm_v3.h"

u32 MBi_GetCommStateWord(void)
{
    return g_MbCommCommon->state_word;
}
