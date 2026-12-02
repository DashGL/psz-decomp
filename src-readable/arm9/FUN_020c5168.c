// FUN_020c5168 - readable. matched: src/arm9/FUN_020c5168.c
/* Preserve trailing bytes past offset in a stack or aligned heap buffer during LZ decompression. */
#include <psz_engine_v5.h>

u32 LzStream_DecompressWithTail(LzStreamCtx *stream, u32 dst_addr, u32 src_addr,
                                u32 total_bytes, u32 split_offset)
{
    u32 stack_tail[64];
    u32 tail_bytes = total_bytes - split_offset;
    u32 dec_status;

    stream->tail_src_addr = dst_addr + split_offset;
    if (!tail_bytes) {
        stream->tail_buf_addr = 0;
        return LzStream_DecompressCore(stream, dst_addr, src_addr);
    }
    if (tail_bytes <= LZ_TAIL_STACK_LIMIT) {
        stream->tail_buf_addr = ENG5_PTR_TO_U32(stack_tail);
        ENG5_MEMCPY_RAW(stack_tail, ENG5_U32_TO_PTR(stream->tail_src_addr), tail_bytes);
        return LzStream_DecompressCore(stream, dst_addr, src_addr);
    }
    stream->tail_buf_addr = ENG5_PTR_TO_U32(psz_new_aligned(tail_bytes, LZ_TAIL_HEAP_ALIGN));
    if (stream->tail_buf_addr) {
        ENG5_MEMCPY_RAW(ENG5_U32_TO_PTR(stream->tail_buf_addr),
                        ENG5_U32_TO_PTR(stream->tail_src_addr), tail_bytes);
        dec_status = LzStream_DecompressCore(stream, dst_addr, src_addr);
        psz_delete_array(ENG5_U32_TO_PTR(stream->tail_buf_addr));
        return dec_status;
    }
    return 0;
}
