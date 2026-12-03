// FUN_02066dd0 - readable. matched: src/arm9/FUN_02066dd0.c
/* Install a destructor callback to run when an OSThread exits. */
#include <psz_nitro_arm_v2.h>

void OS_SetThreadDestructor(OSThread *thread, OSThreadDestructor dtor)
{
    thread->destructor = dtor;
}
