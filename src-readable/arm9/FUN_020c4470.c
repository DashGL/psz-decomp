// FUN_020c4470 - readable. matched: src/arm9/FUN_020c4470.c
/* Initialize a TaggedNameRecord with up to 12 ASCII characters when text is non-null. */
#include <psz_engine_v3.h>

TaggedNameRecord *TaggedName_InitAscii(TaggedNameRecord *rec, const char *text)
{
    MI_CpuFill8(rec, 0, TAGNAME_HDR_BYTES);
    MI_CpuFill8(rec->body.ascii, 0, TAGNAME_BODY_BYTES);
    if (text) {
        s32 ch_idx;
        rec->encoding_kind = TAGNAME_ENCODING_ASCII;
        for (ch_idx = 0; ch_idx < TAGNAME_ASCII_MAX_LEN && text[ch_idx]; ch_idx++)
            rec->body.ascii[ch_idx] = text[ch_idx];
    }
    return rec;
}
