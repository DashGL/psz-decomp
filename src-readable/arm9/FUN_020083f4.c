// FUN_020083f4 - readable. matched: src/arm9/FUN_020083f4.c
/* Forwarding veneer from stricmp to the case-insensitive string comparator. */
#include <psz_sdk_arm_v3.h>

s32 MSL_StrICmpVeneer(const char *lhs, const char *rhs)
{
    return MSL_StrICmp(lhs, rhs);
}
