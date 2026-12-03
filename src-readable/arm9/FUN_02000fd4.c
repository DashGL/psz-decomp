// FUN_02000fd4 - readable. matched: src/arm9/FUN_02000fd4.c
/* Write count elements of size bytes to an MSL FILE stream with buffered, line-buffered, or direct output. */
#include "psz_arm9_final_a.h"

u32 FaMsl_Fwrite(const unsigned char *src_buf, u32 elem_size, u32 elem_count, FaFileStream *stream)
{
    u32 remaining, written, chunk_len;
    unsigned char *newline_ptr;
    int is_buffered;

    if (!FaMsl_Fwide(stream, 0))
        FaMsl_Fwide(stream, -1);
    remaining = elem_size * elem_count;
    if (!remaining || stream->status[1] || !stream->mode.file_kind)
        return 0;
    is_buffered = !stream->mode.binary_io || stream->mode.buffer_mode == 2 || stream->mode.buffer_mode == 1;
    if (!stream->state.io_state && (stream->mode.io_mode & 2)) {
        stream->state.io_state = 1;
        FaMsl_PrepBuffer(stream);
    }
    if (stream->state.io_state != 1) {
        stream->status[1] = 1;
        stream->available = 0;
        return 0;
    }
    written = 0;
    if (remaining && (stream->current != stream->base || is_buffered)) {
        stream->available = stream->capacity - FA_U32(stream->current - stream->base);
        do {
            chunk_len = stream->available;
            newline_ptr = 0;
            if (chunk_len > remaining)
                chunk_len = remaining;
            if (stream->mode.buffer_mode == 1 && chunk_len) {
                newline_ptr = FaMsl_Memchr(src_buf, 10, chunk_len);
                if (newline_ptr)
                    chunk_len = FA_U32(newline_ptr + 1 - src_buf);
            }
            if (chunk_len) {
                FaMsl_Memcpy(stream->current, src_buf, chunk_len);
                src_buf += chunk_len;
                remaining -= chunk_len;
                stream->current += chunk_len;
                stream->available -= chunk_len;
            }
            if (!stream->available || newline_ptr || !stream->mode.buffer_mode) {
                if (FaMsl_FlushBuffer(stream, 0)) {
                    stream->status[1] = 1;
                    remaining = 0;
                    stream->available = 0;
                    break;
                }
            }
            written += chunk_len;
        } while (remaining && is_buffered);
    }
    if (remaining && !is_buffered) {
        unsigned char *saved_base = stream->base;
        u32 saved_cap = stream->capacity;
        stream->base = FA_UCHAR_PTR(src_buf);
        stream->capacity = remaining;
        stream->current = FA_UCHAR_PTR(src_buf) + remaining;
        if (!FaMsl_FlushBuffer(stream, &chunk_len))
            written += chunk_len;
        else {
            stream->status[1] = 1;
            stream->available = 0;
        }
        stream->base = saved_base;
        stream->capacity = saved_cap;
        FaMsl_PrepBuffer(stream);
        stream->available = 0;
    }
    if (stream->mode.buffer_mode != 2)
        stream->available = 0;
    return written / elem_size;
}
