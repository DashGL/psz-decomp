// FUN_02003b40 - readable. matched: src/arm9/FUN_02003b40.c
/* Dispatch a POSIX signal handler under the recursive signal mutex, resetting non-ignored handlers (raise). */
#include "psz_sdk_arm_v4.h"

s32 MSL_RaiseSignal(s32 sig_num)
{
    MslV4SigHandler sig_fn;

    if (sig_num < MSL_V4_SIG_MIN || sig_num > MSL_V4_SIG_MAX)
        return -1;
    if (!NITRO_V4_OsTryLockMutex(g_MslV4SigMutex)) {
        g_MslV4SigLockOwner.val = g_MslV4ThreadInfo.curr->id;
        g_MslV4SigLockDepth.val = 1;
    } else if (g_MslV4SigLockOwner.val == g_MslV4ThreadInfo.curr->id)
        g_MslV4SigLockDepth.val++;
    else {
        NITRO_V4_OsLockMutex(g_MslV4SigMutex);
        g_MslV4SigLockOwner.val = g_MslV4ThreadInfo.curr->id;
        g_MslV4SigLockDepth.val = 1;
    }
    sig_fn = g_MslV4SigHandlers[sig_num - 1];
    if (sig_fn != MSL_V4_SIG_IGN)
        g_MslV4SigHandlers[sig_num - 1] = 0;
    if (--g_MslV4SigLockDepth.val == 0)
        NITRO_V4_OsUnlockMutex(g_MslV4SigMutex);
    if (sig_fn == MSL_V4_SIG_IGN || (!sig_fn && sig_num == MSL_V4_SIG_MIN))
        return 0;
    if (!sig_fn)
        MSL_V4_Exit(0);
    sig_fn(sig_num);
    return 0;
}
