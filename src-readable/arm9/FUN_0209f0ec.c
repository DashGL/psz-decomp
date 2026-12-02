// FUN_0209f0ec - readable. matched: src/arm9/FUN_0209f0ec.c
/* Release the world-FX slot manager's rank count and archive buffers, closing the ZARC if active. */
#include <psz_ui_v3.h>

WorldFxSlotMgr *WorldFxSlotMgr_ReleaseBuffers(WorldFxSlotMgr *mgr)
{
    if (mgr->rank_counts) {
        NpcDataMgr_ReleaseEntry(mgr->rank_counts);
        mgr->rank_counts = 0;
    }
    if (mgr->archive_buf) {
        if (mgr->archive_mode == WORLD_FX_ARCHIVE_ACTIVE)
            ZarcBase_Close(mgr);
        NpcDataMgr_ReleaseEntry(mgr->archive_buf);
        mgr->archive_buf = 0;
    }
    return mgr;
}
