// FUN_02026454 - readable. matched: src/arm9/FUN_02026454.c
/* Initialize a SOCL command pipe's message queue, mutex, and worker OSThread from arena_ptr. */
#include "psz_nns_arm_v3.h"

u32 SOCLi_InitPipeThread(u32 arena_ptr, SoclCommandPipe *pipe, const SoclPipeThreadParam *pipe_spec)
{
    u32 thread_bytes = SOCLi_CalcPipeThreadSize(pipe_spec);

    OS_InitMessageQueue(pipe->msg_queue, NNS3_PTR(arena_ptr), pipe_spec->queue_max);
    OS_InitMutex(pipe->mutex);
    OS_CreateThread(pipe->thread_head, NNS3_FN_PTR(SOCLi_CommandPipeThread), pipe,
                    arena_ptr + thread_bytes, pipe_spec->stack_size, pipe_spec->priority);
    OS_WakeupThreadDirect(pipe->thread_head);
    return arena_ptr + thread_bytes;
}
