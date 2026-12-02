// FUN_02030d5c - readable. matched: src/arm9/FUN_02030d5c.c
/* Copy a 4-byte stage coordinate key structure field by field. */
#include <psz_stage_v2.h>

StageCoordKey *StageCoordKey_Copy(StageCoordKey *out_key, const StageCoordKey *in_key)
{
    out_key->area = in_key->area;
    out_key->room = in_key->room;
    out_key->sub = in_key->sub;
    out_key->flags = in_key->flags;
    return out_key;
}
