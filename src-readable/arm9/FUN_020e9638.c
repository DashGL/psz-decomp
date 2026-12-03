// FUN_020e9638 - readable. matched: src/arm9/FUN_020e9638.c
/* Reset the DWC transport sent packet count and queued byte counters to zero. */
#include "psz_upper_v4.h"

void DwcTransport_ResetSendStats(void)
{
    DwcTransportStats *stats = &g_DwcTransportStats;
    stats->sent_packets = 0;
    stats->queued_bytes = 0;
}
