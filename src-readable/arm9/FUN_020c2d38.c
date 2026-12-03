// FUN_020c2d38 - readable. matched: src/arm9/FUN_020c2d38.c
/* Release up to three active sub-handles owned by a slot record. */
#include "psz_upper_v2.h"

void UpperSlot_ReleaseSubHandles(UpperSubObjRecord *record)
{
    if (record->sub_a)
        Upper2_ReleaseSubHandle(record->sub_a);
    if (record->sub_b)
        Upper2_ReleaseSubHandle(record->sub_b);
    if (record->sub_c)
        Upper2_ReleaseSubHandle(record->sub_c);
}
