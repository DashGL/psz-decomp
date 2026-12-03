// FUN_020dd250 - readable. matched: src/arm9/FUN_020dd250.c
/* Return 1 if a DWC account record has both valid profile bits and the login flag set. */
#include "psz_upper_v3.h"

u32 DwcAcc_IsGsProfileValid(const DwcAccFriendData *record)
{
    if (DwcAcc_IsValidProfileBits(record) && DwcAcc_IsLoginFlagSet(record))
        return 1;
    return 0;
}
