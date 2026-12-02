// FUN_0200d928 - readable. matched: src/arm9/FUN_0200d928.c
/* Read a global sequence driver variable into the caller's output slot. */
#include <psz_sdk_arm.h>

u32 NNS_SndPlayerReadGlobalVariable(u32 var_no, u16 *out_val)
{
    *out_val = SDK_ARM_U16(SND_GetPlayerGlobalVariable(var_no));
    return 1;
}
