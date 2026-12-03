// FUN_0205a624 - readable. matched: src/arm9/FUN_0205a624.c
/* Load an ARM9 or ARM7 overlay descriptor from the cached overlay table or fall back to ROM table lookup. */
#include "psz_arm_tail_v1.h"

int AT1_FS_LoadOverlayInfo(int *ov_info, int target, u32 id)
{
    int file_buf[18];
    At1FsFileId file_id;
    At1FsOvtCache *cache = (target == 0) ? &g_FsArm9OvtCache : &g_FsArm7OvtCache;
    u8 *table_buf = cache->buf;

    if (table_buf) {
        u32 byte_off = id * FS_OVERLAY_ENTRY_SIZE;
        const void *entry_src;
        if (!(byte_off < cache->len))
            return 0;
        entry_src = table_buf + byte_off;
        AT1_MI_CpuCopy8(entry_src, ov_info, FS_OVERLAY_ENTRY_SIZE);
        ov_info[8] = target;
        AT1_FS_InitFile(file_buf);
        FSi_GetOverlayFileId(&file_id, ov_info);
        if (!AT1_FS_OpenFileFast(file_buf, file_id))
            return 0;
        ov_info[9] = file_buf[9];
        ov_info[10] = file_buf[10] - file_buf[9];
        AT1_FS_CloseFile(file_buf);
        return 1;
    }
    {
        At1FsRomOverlayHeader *hdr = FS_ROM_OVT_HEADER_PTR;
        return FSi_LoadOverlayInfoFromRom(ov_info, target, id, g_FsRomArchive,
                                          hdr->arm9_ovt_off, hdr->arm9_ovt_len,
                                          hdr->arm7_ovt_off, hdr->arm7_ovt_len);
    }
}
