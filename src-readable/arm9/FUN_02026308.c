// FUN_02026308 - readable. matched: src/arm9/FUN_02026308.c
/* Compute the 4-byte-aligned message queue and stack byte total for a pipe worker thread. */
#include "psz_nns_arm_v3.h"

u32 SOCLi_CalcPipeThreadSize(const SoclPipeThreadParam *pipe_spec)
{
    u32 queue_bytes = SOCLi_RoundUp4(NNS3_U32(pipe_spec->queue_max) * 4);

    return queue_bytes + SOCLi_RoundUp4(pipe_spec->stack_size);
}
