// FUN_0205a52c - readable. matched: src/arm9/FUN_0205a52c.c
/* Load an ARM9 or ARM7 overlay header entry from the archive overlay table and resolve its FAT span. */
#include "psz_nitro_arm_v5.h"

s32 FSi_LoadOverlayInfoCore(FSOverlayInfo *ov, u32 target, u32 id, FSArchive *arc,
                            u32 ov9_base, u32 ov9_size, u32 ov7_base, u32 ov7_size)
{
    FSFile ov_file;
    FSFileId ov_file_id;
    u32 tbl_off;
    u32 tbl_base;
    u32 tbl_size;
    FSOverlayInfoFull *ov_full = N5_OV_INFO(ov);
    if (target == MI_PROCESSOR_ARM9) {
        tbl_base = ov9_base;
        tbl_size = ov9_size;
    } else {
        tbl_base = ov7_base;
        tbl_size = ov7_size;
    }
    tbl_off = id * FS_OVERLAY_HDR_BYTES;
    if (tbl_off >= tbl_size)
        return 0;
    FS_InitFile(&ov_file);
    if (!FS_OpenFileDirect(&ov_file, arc, tbl_base + tbl_off, tbl_base + tbl_size, ~0u))
        return 0;
    if (FS_ReadFile(&ov_file, ov, FS_OVERLAY_HDR_BYTES) != FS_OVERLAY_HDR_BYTES) {
        FS_CloseFile(&ov_file);
        return 0;
    }
    FS_CloseFile(&ov_file);
    ov_full->target = target;
    ov_file_id = FS_GetOverlayFileID(ov);
    if (!FS_OpenFileFast(&ov_file, ov_file_id))
        return 0;
    ov_full->file_pos = N5_FS_FILE_REC(&ov_file)->prop.file.top;
    ov_full->file_len = N5_FS_FILE_REC(&ov_file)->prop.file.bottom - N5_FS_FILE_REC(&ov_file)->prop.file.top;
    FS_CloseFile(&ov_file);
    return 1;
}
