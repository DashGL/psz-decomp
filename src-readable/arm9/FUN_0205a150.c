// FUN_0205a150 - readable. matched: src/arm9/FUN_0205a150.c
/* Read bytes synchronously from an open FSFile via the internal read/write dispatcher. */
#include "psz_nitro_arm_v3.h"

int FS_ReadFile(FSFile *file, void *dst_buf, s32 read_len)
{
    return FSi_ReadWriteFile(file, dst_buf, read_len, FALSE);
}
