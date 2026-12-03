// FUN_02056fbc - readable. matched: src/arm9/FUN_02056fbc.c
/* Zero the Game Card lock word via BIOS CpuSet and allocate an OS bus lock ID. */
#include "psz_nitro_arm_v3.h"

void CARDi_InitLockId(void)
{
    u32 zero_word = 0;
    SVC_CpuSet(&zero_word, &g_CardLockWords[2], CARD_LOCK_CPUSET_FILL32_1);
    g_CardLockWords[3] = OS_GetLockID();
}
