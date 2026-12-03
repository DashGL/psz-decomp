// FUN_020ea648 - readable. matched: src/arm9/FUN_020ea648.c
/* Bit-pack primary/backup 43-bit user IDs, flags, and CRC into the 14-byte NVRAM buffer. */
#include "psz_upper_v6.h"

u8 *DwcNvram_PackUserId(void *raw_id_ptr)
{
    DwcNvramRawUserId *src_id = raw_id_ptr;
    DwcU64Words backup_bits;
    u32 backup_lo = UPPER6_TO_U32(src_id->backup_id);
    backup_bits.u32_val[1] = UPPER6_TO_U32(src_id->backup_id >> 32);
    backup_bits.u32_val[0] = backup_lo;
    MI_CpuCopy8(src_id, g_DwcNvramPackedBuf, 5);
    g_DwcNvramPackedBuf[5] = ((UPPER6_TO_U32(src_id->primary_id >> 32) >> 8) & 7)
        | ((backup_bits.u64_val & 0x1f) << 3);
    backup_bits.u64_val >>= 5;
    MI_CpuCopy8(&backup_bits, g_DwcNvramPackedBuf + 6, 4);
    g_DwcNvramPackedBuf[10] = ((backup_bits.u64_val >> 32) & 0x3f)
        | ((src_id->flags & 3) << 6);
    g_DwcNvramPackedBuf[11] = UPPER6_SHIFT_RIGHT_S32(src_id->flags, 2);
    MI_CpuCopy8(&src_id->crc, g_DwcNvramPackedBuf + 12, 2);
    return g_DwcNvramPackedBuf;
}
