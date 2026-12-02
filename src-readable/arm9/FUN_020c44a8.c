// FUN_020c44a8 - readable. matched: src/arm9/FUN_020c44a8.c
/* Initialize a TaggedNameRecord with up to 6 UTF-16 code units when wide_text is non-null. */
#include <psz_engine_v3.h>

TaggedNameRecord *TaggedName_InitUtf16(TaggedNameRecord *rec, const u16 *wide_text)
{
    s32 ch_idx;

    MI_CpuFill8(rec, 0, TAGNAME_HDR_BYTES);
    MI_CpuFill8(rec->body.ascii, 0, TAGNAME_BODY_BYTES);
    if (wide_text) {
        rec->encoding_kind = TAGNAME_ENCODING_UTF16;
        for (ch_idx = 0; ch_idx < TAGNAME_UTF16_MAX_LEN && wide_text[ch_idx]; ++ch_idx)
            rec->body.utf16[ch_idx] = wide_text[ch_idx];
    }
    return rec;
}
