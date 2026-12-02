// FUN_02069978 - readable. matched: src/arm9/FUN_02069978.c
/* Release the global NitroSDK sound subsystem mutex. */
#include <psz_nns_g3d.h>

void SND_UnlockMutex(void)
{
    OS_UnlockMutexAddr(SND_MUTEX_ADDR);
}
