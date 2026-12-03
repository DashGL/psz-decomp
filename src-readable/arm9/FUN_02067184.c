// FUN_02067184 - readable. matched: src/arm9/FUN_02067184.c
/* Initialize an OSMutex to the unlocked state with an empty wait queue. */
#include <psz_nitro_arm_v2.h>

void OS_InitMutex(OSMutex *mutex)
{
    mutex->queue.tail = 0;
    mutex->queue.head = 0;
    mutex->thread = 0;
    mutex->count = 0;
}
