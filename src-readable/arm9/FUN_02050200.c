// FUN_02050200 - readable. matched: src/arm9/FUN_02050200.c
/* Pack a StageObjectRecord's signed (type, subtype) pair into a 32-bit search key. */
#include <psz_object.h>

u32 StageObjectRecord_GetKey(const StageObjectRecord *rec)
{
    u32 high = rec->type;
    u32 low = rec->subtype;

    return (high << 16) | low;
}
