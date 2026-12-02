// FUN_020ba0bc - readable. matched: src/arm9/FUN_020ba0bc.c
/* Return the global AsyncTaskManager singleton instance pointer. */
#include <psz_engine.h>

void *AsyncTaskMgr_GetInstance(void)
{
    return g_AsyncTaskMgr;
}
