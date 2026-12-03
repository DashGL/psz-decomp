// FUN_020dd6e0 - readable. matched: src/arm9/FUN_020dd6e0.c
/* Initialize a DWC user data block for the specified 32-bit game code. */
#include "psz_upper_v1.h"

void DwcAcc_CreateUserData(void *userdata, s32 gamecode)
{
    DwcAcc_InitUserData(userdata, gamecode);
}
