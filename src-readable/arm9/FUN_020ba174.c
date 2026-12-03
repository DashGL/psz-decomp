// FUN_020ba174 - readable. matched: src/arm9/FUN_020ba174.c
/* Allocate a destination buffer for a Nitro FS file and enqueue an async compressed or raw load task. */
#include "psz_game_v10.h"

void *FsFile_StartAsyncLoadAlloc(const char *path, int callback, int callback_arg, int heap_or_align)
{
    void *dst_buf = 0;

    if (G10_AsyncQueueSingleton) {
        FSFile file;
        FS_InitFile(&file);
        if (FS_OpenFile(&file, path)) {
            int file_size = G10_FSFILE_END(file) - G10_FSFILE_START(file);
            if (G10_AS_U32(file_size) > G10_COMP_HDR_SIZE) {
                G10CompHeader hdr;
                FS_ReadFile(&file, &hdr, G10_COMP_HDR_SIZE);
                if (G10_CompHeaderIsValid(&hdr)) {
                    dst_buf = G10_AllocAlignedHeap(hdr.unpacked_size, heap_or_align);
                    if (dst_buf) {
                        int comp_len = file_size - G10_COMP_HDR_SIZE;
                        void *task = G10_AllocAsyncTask(G10_ASYNC_TASK_SIZE);
                        if (task)
                            G10_AsyncTaskStartComp(task, &file, dst_buf, comp_len, hdr.unpacked_size, hdr.extra_param, callback, callback_arg, G10_AsyncQueueSingleton);
                    }
                    return dst_buf;
                }
                FS_SeekFile(&file, 0, FS_SEEK_SET);
            }
            if (file_size > 0) {
                dst_buf = G10_AllocAlignedHeap(file_size, heap_or_align);
                if (dst_buf) {
                    void *task = G10_AllocAsyncTask(G10_ASYNC_TASK_SIZE);
                    if (task)
                        G10_AsyncTaskStartRaw(task, &file, dst_buf, file_size, callback, callback_arg, G10_AsyncQueueSingleton);
                }
            }
        }
    }
    return dst_buf;
}
