// FUN_0200376c - readable. matched: src/arm9/FUN_0200376c.c
/* Thread-safe formatted print to stdout using MSL recursive file mutex and __pformatter (printf). */
#include "psz_sdk_arm_v4.h"

s32 MSL_Printf(const char *format, ...)
{
    s32 written;

    if (MSL_V4_Fwide(g_MslV4StdoutFile, -1) >= 0)
        return -1;
    if (!NITRO_V4_OsTryLockMutex(g_MslV4FileMutex)) {
        g_MslV4LockOwner[MSL_V4_STDOUT_LOCK_SLOT] = MSL_V4_CUR_THREAD_ID();
        g_MslV4LockDepth[MSL_V4_STDOUT_LOCK_SLOT] = 1;
    } else if (g_MslV4LockOwner[MSL_V4_STDOUT_LOCK_SLOT] == MSL_V4_CUR_THREAD_ID())
        ++g_MslV4LockDepth[MSL_V4_STDOUT_LOCK_SLOT];
    else {
        NITRO_V4_OsLockMutex(g_MslV4FileMutex);
        g_MslV4LockOwner[MSL_V4_STDOUT_LOCK_SLOT] = MSL_V4_CUR_THREAD_ID();
        g_MslV4LockDepth[MSL_V4_STDOUT_LOCK_SLOT] = 1;
    }
    written = MSL_V4_PFormatter(MSL_V4_FileWrite, g_MslV4StdoutFile, format, MSL_V4_VA_START(format));
    if (--g_MslV4LockDepth[MSL_V4_STDOUT_LOCK_SLOT] == 0)
        NITRO_V4_OsUnlockMutex(g_MslV4FileMutex);
    return written;
}
