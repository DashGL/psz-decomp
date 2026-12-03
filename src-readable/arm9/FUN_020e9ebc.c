// FUN_020e9ebc - readable. matched: src/arm9/FUN_020e9ebc.c
/* Unpack bit-packed primary/backup user IDs, flags, and CRC from NVRAM buffer. */
#include "psz_upper_v6.h"

void DwcNvram_UnpackUserId(DwcNvramRawUserId *out_id)
{
    MI_CpuCopy8(g_DwcNvramPackedBuf, &out_id->primary_id, 6);
    out_id->primary_id &= DWC_NVRAM_ID_43BIT_MASK;
    MI_CpuCopy8(g_DwcNvramPackedBackup, &out_id->backup_id, 6);
    out_id->backup_id >>= 3;
    out_id->backup_id &= DWC_NVRAM_ID_43BIT_MASK;
    MI_CpuCopy8(g_DwcNvramPackedFlags, &out_id->flags, 2);
    out_id->flags = UPPER6_SHIFT_RIGHT_S32(out_id->flags, 6);
    out_id->flags &= 0x3ff;
    MI_CpuCopy8(g_DwcNvramPackedCrc, &out_id->crc, 2);
}
