// FUN_020d5d84 - readable. matched: src/arm9/FUN_020d5d84.c
/* Resolve all three GameSpy NATNeg matchup server hostnames and return 1 if all succeeded. */
#include "psz_upper_v8.h"

s32 NatNeg_ResolveServers(void)
{
    if (!g_NatNegGlobals.matchup1_ip)
        g_NatNegGlobals.matchup1_ip = NatNeg_ResolveHost(g_NatNegGlobals.matchup1_override, g_NatNegServer1Host);
    if (!g_NatNegGlobals.matchup2_ip)
        g_NatNegGlobals.matchup2_ip = NatNeg_ResolveHost(g_NatNegGlobals.matchup2_override, g_NatNegServer2Host);
    if (!g_NatNegGlobals.matchup3_ip)
        g_NatNegGlobals.matchup3_ip = NatNeg_ResolveHost(g_NatNegGlobals.matchup3_override, g_NatNegServer3Host);
    if (!g_NatNegGlobals.matchup1_ip || !g_NatNegGlobals.matchup2_ip || !g_NatNegGlobals.matchup3_ip)
        return 0;
    return 1;
}
