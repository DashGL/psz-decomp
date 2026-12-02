// FUN_020be45c - readable. matched: src/arm9/FUN_020be45c.c
/* Construct a 2D collision manager by zeroing counters and initializing all 100 slots. */
#include <psz_engine_v4.h>

Col2DMgr *Col2DMgr_Ctor(Col2DMgr *mgr)
{
    mgr->next_handle = 0;
    mgr->active_count = 0;
    Col2DMgr_InitSlots(mgr);
    mgr->next_handle = 0;
    mgr->active_count = 0;
    return mgr;
}
