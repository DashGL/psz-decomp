// FUN_020c7590 - readable. matched: src/arm9/FUN_020c7590.c
/* Parse a dotted-quad IPv4 string into an address word, or ~0u on failure. */
#include "psz_upper_v2.h"

u32 GsSocket_InetAddr(const char *addr_str)
{
    u32 parsed_ip;
    if (Soc_InetAtoN(addr_str, &parsed_ip) == 0)
        return ~0u;
    return parsed_ip;
}
