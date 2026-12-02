// FUN_020117f4 - readable. matched: src/arm9/FUN_020117f4.c
/* Open a memory-resident sound archive stream and copy its 0x40-byte stream header. */
#include <psz_sdk_arm.h>

u32 NNSi_SndArcStrmOpenMem(NnsSndArcStrmPlayer *strm_player, u32 file_id)
{
    void *mem_base = NNS_SndArcGetFileAddress(file_id);

    strm_player->file_offset = SDK_ARM_U32(mem_base);
    MI_CpuCopy8(mem_base, strm_player->strm_info, NNS_SND_STRM_INFO_BYTES);
    return 1;
}
