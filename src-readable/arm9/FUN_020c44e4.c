// FUN_020c44e4 - readable. matched: src/arm9/FUN_020c44e4.c
/* Copy the 2-byte header and 14-byte body of a TaggedNameRecord from src to dst. */
#include <psz_engine_v3.h>

void TaggedName_Copy(TaggedNameRecord *dst, const TaggedNameRecord *src)
{
    MI_CpuCopy8(src, dst, TAGNAME_HDR_BYTES);
    MI_CpuCopy8(src->body.ascii, dst->body.ascii, TAGNAME_BODY_BYTES);
}
