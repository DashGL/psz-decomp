// FUN_0205a140 - readable. matched: src/arm9/FUN_0205a140.c
/* Read bytes from an open FSFile asynchronously via the internal read/write dispatcher. */
#include "psz_nitro_arm_v3.h"

s32 FS_ReadFileAsync(FSFile *file, void *dst_buf, s32 read_len)
{
    return FSi_ReadWriteFile(file, dst_buf, read_len, TRUE);
}
