// FUN_020ba2d4 - readable. matched: src/arm9/FUN_020ba2d4.c
/* Open a Nitro FS file, decompressing in place when a valid 16-byte compressed header is present, and return bytes read. */
#include "psz_game_v10.h"

int FsFile_LoadSyncOrDecompress(const char *path, char *dst_buf)
{
    int bytes_read = -1;
    FSFile file;

    FS_InitFile(&file);
    if (FS_OpenFile(&file, path)) {
        bytes_read = G10_FSFILE_END(file) - G10_FSFILE_START(file);
        if (G10_AS_U32(bytes_read) > G10_COMP_HDR_SIZE) {
            G10CompHeader hdr;
            FS_ReadFile(&file, &hdr, G10_COMP_HDR_SIZE);
            if (G10_CompHeaderIsValid(&hdr)) {
                char decomp_ctx[0x14];
                char *comp_src;
                bytes_read -= G10_COMP_HDR_SIZE;
                comp_src = dst_buf + hdr.unpacked_size - bytes_read;
                FS_ReadFile(&file, comp_src, bytes_read);
                G10_DecompCtxInit(decomp_ctx);
                bytes_read = G10_DecompRun(decomp_ctx, dst_buf, comp_src, hdr.unpacked_size, hdr.extra_param);
                DC_FlushRange(dst_buf, bytes_read);
            } else {
                FS_SeekFile(&file, 0, FS_SEEK_SET);
                bytes_read = FS_ReadFile(&file, dst_buf, bytes_read);
            }
        } else
            bytes_read = FS_ReadFile(&file, dst_buf, bytes_read);
        FS_CloseFile(&file);
    }
    return bytes_read;
}
