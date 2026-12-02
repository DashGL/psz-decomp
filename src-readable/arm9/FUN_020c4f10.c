// FUN_020c4f10 - readable. matched: src/arm9/FUN_020c4f10.c
/* Compute an inverted CRC-32 checksum over buf using the save context's CRC table. */
#include <psz_engine_v2.h>

u32 SaveTask_CalcCrc32(SaveCrcCtx *ctx, const void *buf, u32 byte_len)
{
    u32 crc_acc = 0;

    crc_acc = ~0u;
    Crc32_UpdateTable(ctx->crc_table, &crc_acc, buf, byte_len);
    return ~crc_acc;
}
