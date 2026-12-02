// FUN_0208c048 - readable. matched: src/arm9/FUN_0208c048.c
/* Allocate and construct the next StagePortal when the active room record references its sequence ID. */
#include <psz_net.h>

extern s32 g_StagePortalSeq;
extern StageZoneMgr *g_StageZoneMgr;

void *StagePortal_CreateIfReferenced(void *owner)
{
    s32 seq_idx = g_StagePortalSeq++;
    StageZoneMgr *zone_mgr = g_StageZoneMgr;
    StageRoomRec *room_rec = AreaManager_GetRoomRecord(zone_mgr, zone_mgr->active_room);
    s32 ref_idx;

    if (room_rec) {
        for (ref_idx = 0; ref_idx < STAGE_PORTAL_COUNT; ref_idx++) {
            if (room_rec->portal_refs[ref_idx] == seq_idx) {
                void *portal_obj = psz_new(STAGE_PORTAL_OBJ_SIZE);

                if (portal_obj)
                    portal_obj = StagePortal_Ctor(portal_obj, owner, seq_idx);
                return portal_obj;
            }
        }
    }
    return 0;
}
