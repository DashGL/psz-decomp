// FUN_0208e67c - readable. matched: src/arm9/FUN_0208e67c.c
/* Reset a PartyScoreTracker by forwarding to PartyScore_Clear. */
#include <psz_net.h>

void PartyScore_Reset(PartyScoreTracker *tracker)
{
    PartyScore_Clear(tracker);
}
