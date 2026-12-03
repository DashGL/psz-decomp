// FUN_0202642c - readable. matched: src/arm9/FUN_0202642c.c
/* Carve a byte_len region from a monotonic arena cursor and record its descriptor. */
#include "psz_nns_arm_v3.h"

u32 SOCLi_CarveBuffer(u32 arena_ptr, SoclBufferDesc *out_desc, u32 byte_len)
{
    out_desc->ptr = byte_len ? arena_ptr : 0;
    out_desc->size = byte_len;
    return arena_ptr + SOCLi_RoundUp4(byte_len);
}
