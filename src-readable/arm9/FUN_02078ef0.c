// FUN_02078ef0 - readable. matched: src/arm9/FUN_02078ef0.c
/* Unregister a field NPC object, release its two model resource IDs, destroy base, and free self. */
#include <psz_gameplay_v5.h>

FieldNpcObj *FieldNpcObj_DeletingDtor(FieldNpcObj *npc)
{
    s32 res_idx;

    npc->vtable = g_FieldNpcVtable;
    npc->sub_vtable = g_FieldNpcSubVtable;
    FieldNpc_Unregister(npc, npc->npc_slot);
    for (res_idx = 0; res_idx < NPC_RES_SLOT_COUNT; res_idx++) {
        u32 res_id = npc->res_ids[res_idx];

        if (res_id != NPC_RES_ID_NONE) {
            void *cam_mgr = g_FieldCamMgr;
            if (cam_mgr)
                FieldCamMgr_ReleaseRes(cam_mgr, res_id);
        }
    }
    FieldNpc_DestroyBase(npc);
    psz_delete_npc(npc);
    return npc;
}
