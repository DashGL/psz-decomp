// FUN_02000cac - readable. matched: src/arm9/FUN_02000cac.c
/* Raise SIGABRT, mark exit state as aborting, and terminate the process (abort). */
#include <psz_sdk_arm_v3.h>

void MSL_Abort(void)
{
    MSL_RaiseSignal(1);
    g_MslExitState.exiting = 1;
    MSL_Exit(1);
}
