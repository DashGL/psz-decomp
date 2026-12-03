// FUN_020dd7e4 - readable. matched: src/arm9/FUN_020dd7e4.c
/* Forward a DWC account record update to its internal helper. */
#include "psz_upper_v1.h"

void DwcAcc_ProcessRecord(void *record)
{
    DwcAcc_ProcessRecordInternal(record);
}
