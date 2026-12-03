// FUN_020015ac - readable. matched: src/arm9/FUN_020015ac.c
/* Compare count bytes of two buffers lexicographically as unsigned bytes (memcmp). */
#include <psz_sdk_arm_v3.h>

s32 MSL_MemCmp(const u8 *lhs, const u8 *rhs, u32 count)
{
    if (count) {
        do {
            if (*lhs++ != *rhs++) {
                if (lhs[-1] < rhs[-1])
                    return -1;
                return 1;
            }
        } while (--count);
    }
    return 0;
}
