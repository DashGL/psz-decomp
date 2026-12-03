// FUN_0205890c - readable. matched: src/arm9/FUN_0205890c.c
/* Advance the FSFile write position and invoke the mounted archive's write callback. */
#include "psz_nitro_arm_v4.h"

s32 FSi_WriteFileCommand(FSFileDetail *file)
{
    u32 write_pos = file->arg_pos;
    u32 write_len = file->arg_len;
    FSArchiveDetail *owner_arc = file->arc;
    void *src_buf = file->arg_buf;
    file->arg_pos = write_pos + write_len;
    return owner_arc->write_func(owner_arc, src_buf, write_pos, write_len);
}
