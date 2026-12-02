// FUN_020c4434 - readable. matched: src/arm9/FUN_020c4434.c
/* Zero both the 2-byte header and 14-byte payload of a TaggedNameRecord. */
#include <psz_engine_v3.h>

TaggedNameRecord *TaggedName_InitEmpty(TaggedNameRecord *rec)
{
    MI_CpuFill8(rec, 0, TAGNAME_HDR_BYTES);
    MI_CpuFill8(rec->body.ascii, 0, TAGNAME_BODY_BYTES);
    return rec;
}
