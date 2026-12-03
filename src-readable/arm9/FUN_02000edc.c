// FUN_02000edc - readable. matched: src/arm9/FUN_02000edc.c
/* Format an assertion failure message to stderr and abort execution. */
#include <psz_sdk_arm_v3.h>

void MSL_AssertionFailed(s32 fmt, s32 expr, s32 file, s32 line)
{
    MSL_FPrintF(&g_MslStderrFile, fmt, expr, file, line);
    MSL_Abort();
}
