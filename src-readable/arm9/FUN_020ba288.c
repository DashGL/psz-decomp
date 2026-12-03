// FUN_020ba288 - readable. matched: src/arm9/FUN_020ba288.c
/* Open an FSFile by path and return its uncompressed payload size (from 16-byte header if packed). */
#include "psz_upper_v7.h"

u32 FsSync_GetUnpackedFileSize(const char *file_path)
{
    UpperCompHeader comp_hdr;
    UpperFsFileRaw fs_file;
    u32 file_bytes = ~0u;
    FS_InitFile(UPPER7_TO_VOIDPTR(&fs_file));
    if (FS_OpenFile(UPPER7_TO_VOIDPTR(&fs_file), file_path)) {
        file_bytes = fs_file.end_offset - fs_file.start_offset;
        if (file_bytes > UPPER_FS_HEADER_BYTES && FS_ReadFile(UPPER7_TO_VOIDPTR(&fs_file), &comp_hdr, UPPER_FS_HEADER_BYTES) > 0 && LzDecomp_CheckHeader(&comp_hdr))
            file_bytes = comp_hdr.unpacked_size;
        FS_CloseFile(UPPER7_TO_VOIDPTR(&fs_file));
    }
    return file_bytes;
}
