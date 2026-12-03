// FUN_020666f8 - readable. matched: src/arm9/FUN_020666f8.c
/* Create and register an OS thread with stack sentinel words, zeroed stack memory, and initial CPU context. */
#include "psz_arm_tail_v1.h"

void OS_CreateThread(At1OsThreadFull *thread, At1OsThreadFunc func, void *arg, void *stack, u32 stack_size, u32 prio)
{
    int irq_state = AT1_OS_DisableInterrupts();
    int thread_id = OS_AllocThreadId();

    thread->priority = prio;
    thread->id = AT1_U32(thread_id);
    thread->state = 0;
    thread->profiler = 0;
    OSi_InsertThreadToList(thread);
    thread->stack_top = AT1_U32(stack);
    thread->stack_bottom = AT1_U32(stack) - stack_size;
    thread->stack_warning_offset = 0;
    *AT1_U32_PTR(thread->stack_top - 4) = OS_STACK_TOP_MAGIC;
    *AT1_U32_PTR(thread->stack_bottom) = OS_STACK_BOTTOM_MAGIC;
    At1_OsInitThreadQueue(&thread->join_queue);
    OS_InitContext(thread->context, AT1_U32(func), AT1_U32(stack) - 4);
    thread->context[1] = AT1_U32(arg);
    thread->context[15] = AT1_U32(OS_ExitThread);
    AT1_MI_CpuFill32(0, AT1_PTR(AT1_U32(stack) - stack_size + 4), stack_size - 8);
    thread->mutex = 0;
    thread->mutex_queue.head = 0;
    thread->mutex_queue.tail = 0;
    OS_SetThreadDestructor(thread, 0);
    thread->queue = 0;
    thread->link.next = 0;
    thread->link.prev = 0;
    AT1_MI_CpuFill32(0, &thread->specific[0], sizeof(thread->specific));
    thread->alarm_for_sleep = 0;
    AT1_OS_RestoreInterrupts(irq_state);
}
