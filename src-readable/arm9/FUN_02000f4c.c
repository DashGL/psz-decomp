// FUN_02000f4c - readable. matched: src/arm9/FUN_02000f4c.c
/* Flush buffered output bytes from a stdio FILE stream through its write callback and reset the buffer. */
#include <psz_sdk_arm_v3.h>

s32 MSL_FlushFileBuffer(MslFile *file, s32 *bytes_flushed)
{
    s32 pending = file->buffer_ptr - file->buffer;

    if (pending) {
        s32 io_status;
        file->buffer_len = pending;
        if (!MSL_FILE_IS_BINARY(file))
            MSL_CALL_FILE_PREP_STUB(file->buffer, &file->buffer_len);
        io_status = file->write_proc(file->handle, file->buffer, &file->buffer_len, file->ref_con);
        if (bytes_flushed)
            *bytes_flushed = file->buffer_len;
        if (io_status)
            return io_status;
        file->position += file->buffer_len;
    }
    MSL_PrepFileBuffer(SDK_V3_PTR(file));
    return 0;
}
