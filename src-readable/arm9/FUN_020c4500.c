// FUN_020c4500 - readable. matched: src/arm9/FUN_020c4500.c
/* Decode a narrow or UTF-16 tagged string into a UTF-16 output buffer and return written code units. */
#include <psz_engine_v5.h>

u32 TextTag_DecodeUtf16(const TextTagHeader *tagged, u16 *out_buf, u32 out_capacity)
{
    u32 written = 0;

    if (ENG5_EQ_BOOL(tagged->encoding, TEXT_TAG_NARROW) == 1) {
        const s8 *src_narrow = tagged->data.narrow;
        u16 *out_end = (out_buf + out_capacity) - 1;

        while (out_buf < out_end) {
            s32 ch = *src_narrow;

            if (!ch)
                break;
            *out_buf = ENG5_U16_FROM_S32(ch);
            ++written;
            ++src_narrow;
            ++out_buf;
        }
        *out_buf = 0;
        ++written;
    } else {
        const u16 *src_wide = tagged->data.wide;
        u16 *out_end = (out_buf + out_capacity) - 1;

        while (out_buf < out_end) {
            u32 ch = *src_wide;

            if (!ch)
                break;
            *out_buf = ch;
            ++written;
            ++src_wide;
            ++out_buf;
        }
        *out_buf = 0;
        ++written;
    }
    return written;
}
