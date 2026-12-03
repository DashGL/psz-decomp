// FUN_020ba374 - readable. matched: src/arm9/FUN_020ba374.c
/* Allocate a buffer, synchronously load and optionally decompress a Nitro FS file, and write output byte count. */
#include "psz_game_v10.h"

void *FsFile_AllocAndLoadSync(const char *path, int *out_size, int heap_or_align)
{
    FSFile file;
    G10CompHeader hdr;
    u8 decomp_ctx[0x14];
    void *dst_buf = 0;

    *out_size = -1;
    dst_buf = 0;
    FS_InitFile(&file);
    if (FS_OpenFile(&file, path)) {
        u32 file_size = G10_FSFILE_END(file) - G10_FSFILE_START(file);
        if (file_size > G10_COMP_HDR_SIZE) {
            FS_ReadFile(&file, &hdr, G10_COMP_HDR_SIZE);
            if (G10_CompHeaderIsValid(&hdr)) {
                dst_buf = G10_AllocAlignedHeap(G10_AS_U32(hdr.unpacked_size), heap_or_align);
                if (dst_buf) {
                    char *comp_src;
                    file_size -= G10_COMP_HDR_SIZE;
                    comp_src = G10_AS_CHAR_PTR(dst_buf) + hdr.unpacked_size - file_size;
                    FS_ReadFile(&file, comp_src, file_size);
                    G10_DecompCtxInit(decomp_ctx);
                    *out_size = G10_DecompRun(decomp_ctx, G10_AS_CHAR_PTR(dst_buf), comp_src, hdr.unpacked_size, hdr.extra_param);
                    DC_FlushRange(dst_buf, *out_size);
                }
            } else {
                FS_SeekFile(&file, G10_AS_INT(dst_buf), G10_AS_INT(dst_buf));
                dst_buf = G10_AllocAlignedHeap(file_size, heap_or_align);
                if (dst_buf)
                    *out_size = FS_ReadFile(&file, dst_buf, file_size);
            }
        } else {
            dst_buf = G10_AllocAlignedHeap(file_size, heap_or_align);
            if (dst_buf)
                *out_size = FS_ReadFile(&file, dst_buf, file_size);
        }
        FS_CloseFile(&file);
    }
    return dst_buf;
}
