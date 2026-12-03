// FUN_02000cd0 - readable. matched: src/arm9/FUN_02000cd0.c
/* Run global C++ destructors and the registered exit hook unless exiting, then terminate. */
#include <psz_sdk_arm_v3.h>

void MSL_Exit(s32 status)
{
    if (!g_MslExitState.exiting) {
        MW_DestroyGlobalChain();
        if (g_MslExitState.exit_hook) {
            g_MslExitState.exit_hook();
            g_MslExitState.exit_hook = 0;
        }
    }
    MSL_ExitProcess(status);
}
