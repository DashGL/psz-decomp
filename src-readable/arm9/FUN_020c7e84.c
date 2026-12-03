// FUN_020c7e84 - readable. matched: src/arm9/FUN_020c7e84.c
/* Compare two 6-byte IPv4+port endpoints, returning 0 if equal and 1 if different. */
#include "psz_upper_v2.h"

s32 GsCore_CompareEndpoint(const GsEndpointAddr *lhs, const GsEndpointAddr *rhs)
{
    if (lhs->ip != rhs->ip)
        return 1;
    if (lhs->port != rhs->port)
        return 1;
    return 0;
}
