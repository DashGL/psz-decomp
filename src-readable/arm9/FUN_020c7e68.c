// FUN_020c7e68 - readable. matched: src/arm9/FUN_020c7e68.c
/* Compare two 16-byte GameSpy key/digest buffers using memcmp. */
#include "psz_upper_v1.h"

s32 GsCommon_CompareKey16(const void *lhs, const void *rhs)
{
    return Upper_MemCmp(lhs, rhs, GS_KEY16_BYTE_LEN);
}
