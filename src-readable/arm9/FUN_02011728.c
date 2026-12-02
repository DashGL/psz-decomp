// FUN_02011728 - readable. matched: src/arm9/FUN_02011728.c
/* Open a NitroFS-backed sound archive stream file and read its 0x40-byte stream header. */
#include <psz_sdk_arm.h>

s32 NNSi_SndArcStrmOpenFile(NnsSndArcStrmPlayer *strm_player, u32 file_id)
{
    NnsSndArcFileId arc_file_id;

    if (NNS_SndArcReadFile(file_id, strm_player->strm_info, NNS_SND_STRM_INFO_BYTES, 0) != NNS_SND_STRM_INFO_BYTES)
        return 0;
    NNS_SndArcGetFileId(&arc_file_id);
    if (!FS_OpenFileFast(&strm_player->file, arc_file_id))
        return 0;
    strm_player->file_offset = NNS_SndArcGetFileOffset(file_id);
    return 1;
}
