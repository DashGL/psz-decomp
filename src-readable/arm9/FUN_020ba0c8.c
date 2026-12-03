// FUN_020ba0c8 - readable. matched: src/arm9/FUN_020ba0c8.c
/* Queue an asynchronous file load into a caller-provided buffer, auto-detecting 16-byte compressed headers. */
#include "psz_game_v10.h"

int FsFile_StartAsyncLoadToBuf(const char *path, void *dst_buf, int callback, int callback_arg)
{
    FSFile file;
    G10CompHeader hdr;

    if (G10_AsyncQueueSingleton) {
        FS_InitFile(&file);
        if (FS_OpenFile(&file, path)) {
            int file_size = G10_FSFILE_END(file) - G10_FSFILE_START(file);
            if (G10_AS_U32(file_size) > G10_COMP_HDR_SIZE) {
                FS_ReadFile(&file, &hdr, G10_COMP_HDR_SIZE);
                if (G10_CompHeaderIsValid(&hdr)) {
                    void *task;
                    file_size = G10_VOL_INT(file_size - G10_COMP_HDR_SIZE);
                    task = G10_AllocAsyncTask(G10_ASYNC_TASK_SIZE);
                    if (task)
                        G10_AsyncTaskStartComp(task, &file, dst_buf, file_size, hdr.unpacked_size, hdr.extra_param, callback, callback_arg, G10_AsyncQueueSingleton);
                    return 1;
                }
                FS_SeekFile(&file, 0, FS_SEEK_SET);
            }
            if (file_size > 0) {
                void *task = G10_AllocAsyncTask(G10_ASYNC_TASK_SIZE);
                if (task)
                    G10_AsyncTaskStartRaw(task, &file, dst_buf, file_size, callback, callback_arg, G10_AsyncQueueSingleton);
                return 1;
            }
        }
    }
    return 0;
}
