// FUN_0207458c - readable. matched: src/arm9/FUN_0207458c.c
/* Flush and finalize a pending zone card commit once the card subsystem reports ready. */
#include <psz_gameplay_v3.h>

void ZoneCard_FlushPendingCommit(ZoneCardMgr *card_mgr)
{
    if (card_mgr->commit_pending && Gp3_ZoneCardIsReady() == 1) {
        Gp3_ZoneCardFlushState();
        Gp3_ZoneCardFinishCommit();
        card_mgr->commit_pending = 0;
    }
}
