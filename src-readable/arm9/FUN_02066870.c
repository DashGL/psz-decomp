// FUN_02066870 - readable. matched: src/arm9/FUN_02066870.c
/* Invoke the current thread's destructor with a supplied argument before final thread teardown. */
#include <psz_nitro_arm_v2.h>

void OSi_ExitThread_ArgSpecified(void *arg)
{
    OSThread *cur_thread = *g_OSThreadInfoRef.current_ptr;
    OSThreadDestructor dtor_fn = cur_thread->destructor;

    if (dtor_fn) {
        cur_thread->destructor = 0;
        dtor_fn(arg);
        OS_DisableInterrupts();
    }
    OSi_ExitThread_Destroy();
}
