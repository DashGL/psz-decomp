// FUN_020083e8 - readable. matched: src/arm9/FUN_020083e8.c
/* Forwarding veneer from strnicmp to the bounded case-insensitive string comparator. */
#include <psz_sdk_arm_v3.h>

s32 MSL_StrNICmpVeneer(const char *lhs, const char *rhs, s32 count)
{
    return MSL_StrNICmp(lhs, rhs, count);
}
