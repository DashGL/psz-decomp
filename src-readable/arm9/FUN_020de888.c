// FUN_020de888 - readable. matched: src/arm9/FUN_020de888.c
/* Initialize DWC HTTP mutexes, update global SSL toggle, and launch the HTTP worker thread. */
#include "psz_upper_v8.h"

void DwcHttp_StartThread(DwcHttpWork *http, s32 priority)
{
    http->abort_flag = 0;
    Upper8_OsInitMutex(http->main_mutex);
    Upper8_OsInitMutex(http->recv_mutex);
    if (http->use_ssl == 1)
        g_DwcHttpUseSsl = 1;
    else
        g_DwcHttpUseSsl = 0;
    if (!http->thread_created || Upper8_OsIsThreadTerminated(http->thread_obj)) {
        Upper8_OsCreateThread(http->thread_obj, UPPER8_AS_VOID_PTR(DwcHttp_ThreadMain), http, http->thread_stack + DWC_HTTP_THREAD_STACK_SIZE, DWC_HTTP_THREAD_STACK_SIZE, priority);
        Upper8_OsWakeupThreadDirect(http->thread_obj);
    }
}
