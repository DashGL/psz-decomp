// FUN_020dd7cc - readable. matched: src/arm9/FUN_020dd7cc.c
/* Forward a DWC account record query to its internal helper. */
#include "psz_upper_v1.h"

u32 DwcAcc_QueryRecord(void *record)
{
    return DwcAcc_QueryRecordInternal(record);
}
