// FUN_0205a504 - readable. matched: src/arm9/FUN_0205a504.c
/* Build an FSFileID pairing the ROM archive with the given overlay's file index. */
#include "psz_nitro_arm_v3.h"

void FS_GetOverlayFileID(FSFileID *out_id, const FSOverlayInfo *ov)
{
    FSFileID result_id;
    u32 ov_file_id = FS_OV_IMPL(ov)->file_id;
    result_id.arc = g_FsRomArchive;
    result_id.file_id = ov_file_id;
    *out_id = result_id;
}
