// FUN_02011840 - readable. matched: src/arm9/FUN_02011840.c
/* Background worker thread loop that sleeps until woken and drains queued stream load tasks. */
#include <psz_sdk_arm.h>

void NNSi_SndArcStrmThread(NnsSndArcStrmThreadCtx *thread_ctx)
{
    void *task_mutex = thread_ctx->mutex;

    for (;;) {
        OS_SleepThread(thread_ctx->thread_queue);
        for (;;) {
            void *queued_task;
            OS_LockMutex(task_mutex);
            queued_task = NNSi_SndArcStrmPopTask(&thread_ctx->task_list);
            if (!queued_task) {
                OS_UnlockMutex(task_mutex);
                break;
            }
            NNSi_SndArcStrmExecTask(queued_task);
            NNSi_SndArcStrmFreeTask(queued_task);
            OS_UnlockMutex(task_mutex);
        }
    }
}
