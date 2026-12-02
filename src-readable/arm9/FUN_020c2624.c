// FUN_020c2624 - readable. matched: src/arm9/FUN_020c2624.c
/* Cancel pending async loads, free auxiliary payload data, and reset a 2D resource handle. */
#include <psz_engine_v4.h>

void G2dResMgr_ReleaseHandle(G2dResMgr *mgr, s32 *handle_ptr)
{
    s32 slot_idx = *handle_ptr;

    if (slot_idx != G2D_RES_HANDLE_INVALID) {
        if (slot_idx > G2D_RES_SLOT_COUNT)
            *handle_ptr = G2D_RES_HANDLE_INVALID;
        else {
            void *aux_ptr;

            AsyncFileMgr_CancelByRequestId(mgr->slots[slot_idx]->async_req_a);
            AsyncFileMgr_CancelByRequestId(mgr->slots[*handle_ptr]->async_req_b);
            aux_ptr = mgr->slots[*handle_ptr]->payload->aux_buf;
            ENG4_SAFE_FREE_IF_2X(aux_ptr);
            G2dResSlot_Reset(mgr->slots[*handle_ptr]);
            *handle_ptr = G2D_RES_HANDLE_INVALID;
        }
    }
}
