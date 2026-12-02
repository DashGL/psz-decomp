// FUN_0203ed5c - readable. matched: src/arm9/FUN_0203ed5c.c
// Extracts all 22 animation files and the PA parameter table from a mounted player anim NARC and registers them.

#include <psz_player.h>

extern void *g_ResMgr;

void PlayerManager_MountAnimAssets(PlayerManager *mgr, int slot) {
    if (slot >= 0 && slot < PLAYER_SLOT_COUNT) {
        NARCArchive *arc = mgr->anim_narc_slots[slot];
        if (arc && arc->state == NARC_STATE_MOUNTED) {
            void *res_mgr;
            int i;
            mgr->slot_bufs[slot].pa_table_raw = NARC_GetFileByIndex(arc, PLAYER_ANIM_COUNT);
            for (i = 0; i < PLAYER_ANIM_COUNT; i++)
                mgr->slot_bufs[slot].anim_bufs[i] = NARC_GetFileByIndex(mgr->anim_narc_slots[slot], i);
            res_mgr = g_ResMgr;
            if (res_mgr) {
                for (i = 0; i < PLAYER_ANIM_COUNT; i++) {
                    void *anim_buf = mgr->slot_bufs[slot].anim_bufs[i];
                    if (anim_buf)
                        mgr->slot_handles[slot].anim_ids[i] = ResMgr_RegisterAnim(res_mgr, anim_buf, 0, 0);
                }
            }
            mgr->pa_tables[slot] = Rel_ResolveTable(mgr->slot_bufs[slot].pa_table_raw);
        }
    }
}
