// FUN_02000d1c - readable. matched: src/arm9/FUN_02000d1c.c
/* Drain registered atexit callbacks in reverse order under recursive mutex, flush stdio, and finish exit. */
#include "psz_sdk_arm_v4.h"

void MSL_RunExitCallbacks(void)
{
    if (!NITRO_V4_OsTryLockMutex(g_MslV4ExitMutex)) {
        g_MslV4LockOwner[0] = MSL_V4_CUR_THREAD_ID();
        g_MslV4LockDepth[0] = 1;
    } else if (g_MslV4LockOwner[0] == MSL_V4_CUR_THREAD_ID())
        ++g_MslV4LockDepth[0];
    else {
        NITRO_V4_OsLockMutex(g_MslV4ExitMutex);
        g_MslV4LockOwner[0] = MSL_V4_CUR_THREAD_ID();
        g_MslV4LockDepth[0] = 1;
    }
    while (SDK_V4_S32(g_MslV4ExitControl[2]) > 0) {
        MslV4ExitHook fn = g_MslV4AtExitHooks[--g_MslV4ExitControl[2]];
        fn();
    }
    if (--g_MslV4LockDepth[0] == 0)
        NITRO_V4_OsUnlockMutex(g_MslV4ExitMutex);
    if (g_MslV4ExitControl[0]) {
        ((MslV4ExitHook)g_MslV4ExitControl[0])();
        g_MslV4ExitControl[0] = 0;
    }
    MSL_Fflush(0);
    MSL_V4_ExitFinish();
}
