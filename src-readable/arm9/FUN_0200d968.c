// FUN_0200d968 - readable. matched: src/arm9/FUN_0200d968.c
/* Write a global sequence driver variable and return success. */
#include <psz_sdk_arm.h>

u32 NNS_SndPlayerWriteGlobalVariable(u32 var_no, s32 var_val)
{
    SND_SetPlayerGlobalVariable(var_no, var_val);
    return 1;
}
