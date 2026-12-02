// FUN_020b7798 - readable. matched: src/arm9/FUN_020b7798.c
/* Return a pointer to the party record entry at entry_idx. */
#include <psz_engine_v2.h>

PartyRecEntry *PartyRecMgr_GetEntry(PartyRecMgr *mgr, u32 entry_idx)
{
    return &mgr->entries[entry_idx];
}
