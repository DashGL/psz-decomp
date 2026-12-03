// FUN_020dda7c - readable. matched: src/arm9/FUN_020dda7c.c
/* Initialize the DWC auth mutex and launch the background authentication worker thread. */
#include "psz_upper_v8.h"

void DwcAuth_StartThread(void)
{
    DwcAuthWork *work;
    Upper8_OsInitMutex(g_DwcAuthGlobals.ctx->mutex);
    g_DwcAuthGlobals.ctx->abort_flag = 0;
    work = g_DwcAuthGlobals.ctx;
    if (work->thread_created) {
        if (!Upper8_OsIsThreadTerminated(work->thread_obj))
            return;
    }
    work = g_DwcAuthGlobals.ctx;
    Upper8_OsCreateThread(work->thread_obj, UPPER8_AS_VOID_PTR(DwcAuth_ThreadMain), &g_DwcAuthGlobals.ctx, work->thread_stack + DWC_AUTH_THREAD_STACK_SIZE, DWC_AUTH_THREAD_STACK_SIZE, DWC_AUTH_THREAD_PRIO);
    Upper8_OsWakeupThreadDirect(g_DwcAuthGlobals.ctx->thread_obj);
}
