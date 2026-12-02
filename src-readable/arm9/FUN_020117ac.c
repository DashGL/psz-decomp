// FUN_020117ac - readable. matched: src/arm9/FUN_020117ac.c
/* Seek within a NitroFS-backed archive stream file and read audio data into the destination buffer. */
#include <psz_sdk_arm.h>

void NNSi_SndArcStrmReadFile(NnsSndArcStrmPlayer *strm_player, void *dst_buf, s32 read_len, s32 rel_offset)
{
    FS_SeekFile(&strm_player->file, strm_player->file_offset + rel_offset, FS_SEEK_SET);
    FS_ReadFile(&strm_player->file, dst_buf, read_len);
}
