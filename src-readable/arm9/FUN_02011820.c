// FUN_02011820 - readable. matched: src/arm9/FUN_02011820.c
/* Copy a chunk of audio data from a memory-resident archive stream into the destination buffer. */
#include <psz_sdk_arm.h>

u32 NNSi_SndArcStrmReadMem(NnsSndArcStrmPlayer *strm_player, void *dst_buf, u32 read_len, u32 rel_offset)
{
    MI_CpuCopy8(SDK_ARM_PTR(strm_player->file_offset + rel_offset), dst_buf, read_len);
    return read_len;
}
