// FUN_02000e5c - readable. matched: src/arm9/FUN_02000e5c.c
/* Flush all open standard stdio streams (stdin, stdout, stderr), returning -1 on any error. */
#include <psz_sdk_arm_v3.h>

s32 MSL_FlushAllStreams(void)
{
    MslFile *file = &g_MslStdFiles[0];
    s32 status = 0;
    s32 next_idx = 1;

    do {
        if (file->mode.io_mode) {
            if (MSL_FFlush(file))
                status = -1;
        }
        if (next_idx < MSL_FILE_STD_COUNT)
            file = &g_MslStdFiles[next_idx++];
        else
            file = 0;
    } while (file);
    return status;
}
