// FUN_020dc734 - readable. matched: src/arm9/FUN_020dc734.c
/* Read a DWC backup memory section starting at the 12-byte payload offset. */
#include "psz_upper_v1.h"

u32 DwcBm_ReadPayloadSection(const DwcBmRecord *record, void *output)
{
    return DwcBm_ReadSection(record->payload, output);
}
