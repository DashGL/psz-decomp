// FUN_02064ac8 - readable. matched: src/arm9/FUN_02064ac8.c
/* Serialize a Multiboot communication packet header (type and optional type-4 16-bit params). */
#include "psz_nitro_arm_v3.h"

u8 *MBi_PackCommHeader(const MBCommHeader *src_hdr, u8 *dst_buf)
{
    u8 *cursor = dst_buf;
    *cursor++ = src_hdr->type;
    switch (src_hdr->type) {
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
        break;
    case 4:
        cursor[0] = N3_U8(src_hdr->param_a);
        cursor[1] = N3_U8((src_hdr->param_a & 0xff00) >> 8);
        cursor[2] = N3_U8(src_hdr->param_b);
        cursor[3] = N3_U8((src_hdr->param_b & 0xff00) >> 8);
        cursor += 4;
        break;
    default:
        return 0;
    }
    return cursor;
}
