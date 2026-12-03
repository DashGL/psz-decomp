// FUN_020dd894 - readable. matched: src/arm9/FUN_020dd894.c
/* Zero a DWC friend record, write its 64-bit friend key words, and tag it as friend-key type (2). */
#include "psz_upper_v3.h"

void DwcAcc_SetFriendKeyData(DwcAccFriendData *record, u32 key_low, u32 key_high)
{
    Upper_MiCpuFill8(record, 0, DWC_ACC_FRIEND_DATA_SIZE);
    DwcAcc_SetDataPair(record, key_low, key_high);
    DwcAcc_SetFriendType(record, DWC_ACC_TYPE_FRIEND_KEY);
}
