// FUN_020ba730 - readable. matched: src/arm9/FUN_020ba730.c
/* Abort an async read task and clean up its stream when it was actively reading. */
#include <psz_engine_v5.h>

void AsyncTask_AbortIfReading(AsyncReadTask *task)
{
    s32 prev_state = task->state;

    AsyncTask_FinishAbort(task);
    if (prev_state == ASYNC_STATE_READING)
        AsyncTask_CleanupStream(task);
}
