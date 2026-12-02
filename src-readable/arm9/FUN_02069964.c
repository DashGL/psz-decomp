// FUN_02069964 - readable. matched: src/arm9/FUN_02069964.c
/* Acquire the global NitroSDK sound subsystem mutex. */
#include <psz_nns_g3d.h>

void SND_LockMutex(void)
{
    OS_LockMutexAddr(SND_MUTEX_ADDR);
}
