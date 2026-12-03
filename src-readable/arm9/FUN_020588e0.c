// FUN_020588e0 - readable. matched: src/arm9/FUN_020588e0.c
/* Advance the FSFile read position and invoke the mounted archive's read callback. */
#include "psz_nitro_arm_v4.h"

s32 FSi_ReadFileCommand(FSFileDetail *file)
{
    u32 read_pos = file->arg_pos;
    u32 read_len = file->arg_len;
    FSArchiveDetail *owner_arc = file->arc;
    void *dst_buf = file->arg_buf;
    file->arg_pos = read_pos + read_len;
    return owner_arc->read_func(owner_arc, dst_buf, read_pos, read_len);
}
