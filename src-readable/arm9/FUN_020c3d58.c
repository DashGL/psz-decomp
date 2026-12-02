// FUN_020c3d58 - readable. matched: src/arm9/FUN_020c3d58.c
/* Synchronously read a ZARC entry into out_buf, decompressing in-place from
 * the tail of out_buf and flushing DCache when unpacked_size != 0. */
#include <psz_core.h>

typedef struct ZarcDecoder {
    u32 state[5];
} ZarcDecoder;

extern void FUN_020c5158(ZarcDecoder *dec);
extern u32 FUN_020c5168(ZarcDecoder *dec, void *dst, const void *src, u32 unpacked_size, u32 flags);

u32 ZARC_ReadEntrySync(ZARCArchive *zarc, int index, u8 *out_buf)
{
    ZarcEntry entry;
    ZarcDecoder decoder;

    if (ZARC_FindEntry(zarc, &entry, index)) {
        u8 *packed;
        u32 result;

        FS_SeekFile(&zarc->file, entry.offset, FS_SEEK_SET);
        if (!entry.unpacked_size)
            return FS_ReadFile(&zarc->file, out_buf, entry.raw_size);
        packed = out_buf + entry.unpacked_size - entry.raw_size;
        FS_ReadFile(&zarc->file, packed, entry.raw_size);
        FUN_020c5158(&decoder);
        result = FUN_020c5168(&decoder, out_buf, packed, entry.unpacked_size, entry.flags);
        DC_FlushRange(out_buf, result);
        return result;
    }
    return ~0u;
}
