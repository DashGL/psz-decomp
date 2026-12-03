// FUN_020109dc - readable. matched: src/arm9/FUN_020109dc.c
/* Create and start the background sound archive stream worker thread and initialize its mutex/queue. */
#include <psz_sdk_arm_v3.h>

void NNS_SndArcStrmCreateThread(NnsV3SndArcStrmThread *thread_obj, u32 priority)
{
    OS_CreateThread(thread_obj, NNSi_SndArcStrmThreadMain, thread_obj, &thread_obj->stack_sentinel, NNS_V3_SND_STRM_THREAD_STACK_SZ, priority);
    NNS_FndInitList(&thread_obj->command_list, 0);
    OS_InitMutex(thread_obj->mutex);
    thread_obj->queue_head = 0;
    thread_obj->stack_sentinel = 0;
    OS_WakeupThreadDirect(thread_obj);
}
