// FUN_020e25a0 - readable. matched: src/arm9/FUN_020e25a0.c
/* Count how many 12-byte friend records in the list contain valid friend keys. */
#include "psz_upper_v4.h"

s32 DwcFriend_CountValidKeys(const DwcFriendData *records, s32 count)
{
    s32 valid_count = 0;
    s32 index;
    if (!records)
        return 0;
    for (index = 0; index < count; index++, records++)
        if (Upper4_DwcAcc_CheckFriendKey(records))
            valid_count++;
    return valid_count;
}
