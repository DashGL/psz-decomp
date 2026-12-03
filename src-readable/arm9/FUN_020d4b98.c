// FUN_020d4b98 - readable. matched: src/arm9/FUN_020d4b98.c
/* Compare two GT2 connection entries by remote IP address and then remote port. */
#include "psz_upper_v3.h"

s32 Gti2_CompareConnections(Gti2Connection **lhs_entry, Gti2Connection **rhs_entry)
{
    Gti2Connection *lhs = *lhs_entry;
    Gti2Connection *rhs = *rhs_entry;
    u32 rhs_ip = rhs->ip;
    u32 lhs_ip = lhs->ip;
    if (lhs_ip != rhs_ip)
        return UPPER_TO_S32(lhs_ip - rhs_ip);
    return UPPER_TO_S16(lhs->port - rhs->port);
}
