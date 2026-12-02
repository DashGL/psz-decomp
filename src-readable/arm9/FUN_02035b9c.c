// FUN_02035b9c - readable. matched: src/arm9/FUN_02035b9c.c
/* Copy a 6-byte stage tag structure. */
#include <psz_stage_v2.h>

StageTag6 *StageTag6_Copy(StageTag6 *out_tag, const StageTag6 *in_tag)
{
    out_tag->bytes[0] = in_tag->bytes[0];
    out_tag->bytes[1] = in_tag->bytes[1];
    out_tag->bytes[2] = in_tag->bytes[2];
    out_tag->bytes[3] = in_tag->bytes[3];
    out_tag->bytes[4] = in_tag->bytes[4];
    out_tag->bytes[5] = in_tag->bytes[5];
    return out_tag;
}
