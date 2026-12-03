// FUN_020297e8 - readable. matched: src/arm9/FUN_020297e8.c
/* Scan a big-endian 2- or 3-byte SSL cipher suite list for target_id; returns 1 if found. */
#include "psz_nns_arm_v3.h"

u32 CPSi_SslFindCipherInList(u32 list_addr, s32 count, u32 stride, u32 target_id)
{
    s32 idx;
    u32 suite_id;

    for (idx = 0; idx < count; ++idx) {
        suite_id = (NNS3_READ_U8(list_addr) << 8) + NNS3_READ_U8(list_addr + 1);
        if (stride == 3)
            suite_id = (suite_id << 8) + NNS3_READ_U8(list_addr + 2);
        if (suite_id == target_id)
            return 1;
        list_addr += stride;
    }
    return 0;
}
