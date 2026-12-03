// FUN_020dd298 - readable. matched: src/arm9/FUN_020dd298.c
/* Return non-zero if the login status flag bit (bit 3) is set on a DWC account record. */
#include "psz_upper_v3.h"

u32 DwcAcc_IsLoginFlagSet(const DwcAccFriendData *record)
{
    return (DwcAcc_GetFlags(record) & DWC_ACC_FLAG_LOGIN) == DWC_ACC_FLAG_LOGIN;
}
