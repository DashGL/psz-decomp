// FUN_020df6b4 - readable. matched: src/arm9/FUN_020df6b4.c
/* Launch the DWC NetCheck background thread if not already running. */
#include "psz_upper_v8.h"

void DwcNetcheck_StartThread(void)
{
    if (!g_DwcNetcheckCtrl->thread_created || Upper8_OsIsThreadTerminated(g_DwcNetcheckCtrl->thread_obj)) {
        Upper8_OsCreateThread(g_DwcNetcheckCtrl->thread_obj, UPPER8_AS_VOID_PTR(DwcNetcheck_ThreadMain), g_DwcNetcheckCtrl, g_DwcNetcheckCtrl->stack_top, DWC_NETCHECK_STACK_SIZE, DWC_NETCHECK_THREAD_PRIO);
        Upper8_OsWakeupThreadDirect(g_DwcNetcheckCtrl->thread_obj);
    }
}
