// FUN_020870e8 - readable. matched: src/arm9/FUN_020870e8.c
/* Copy the 100-byte save slot summary block if the save manager is ready with a valid slot. */
#include <psz_gameplay_v4.h>

s32 SaveSlot_CopySummaryRecord(SaveMgr *mgr, SaveSummaryRecord *out_summary)
{
    if (SaveSlot_IsReady(mgr)) {
        out_summary->shorts = mgr->summary.shorts;
        out_summary->bytes = mgr->summary.bytes;
        out_summary->words = mgr->summary.words;
        return 1;
    }
    return 0;
}
