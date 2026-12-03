// FUN_02097c78 - readable. matched: src/arm9/FUN_02097c78.c
/* Replace an NPC AI slot's command handle and behavior handler and allocate its action history buffer. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void NpcAiMgr_SetupSlot(NpcAiSlotMgr *mgr, NpcAiSlotInitReq *req)
{
    NpcCmdObj *prev_cmd;
    NpcAiHandlerObj *prev_handler;
    void *alloc_ptr;

    if (req->slot_index < 0 || req->slot_index >= NPC_AI_SLOT_MAX)
        return;
    prev_cmd = mgr->cmd_slots[req->slot_index];
    if (prev_cmd) {
        delete prev_cmd;
        mgr->cmd_slots[req->slot_index] = 0;
    }
    alloc_ptr = psz_new(NPC_AI_CTRL_SIZE);
    if (alloc_ptr)
        alloc_ptr = NpcCmdHandle_Ctor(alloc_ptr, req->actor_id);
    mgr->cmd_slots[req->slot_index] = UIV7_AS_PTR(NpcCmdObj, alloc_ptr);
    prev_handler = mgr->handler_slots[req->slot_index];
    if (prev_handler) {
        delete prev_handler;
        mgr->handler_slots[req->slot_index] = 0;
    }
    alloc_ptr = psz_new(NPC_AI_HANDLER_SIZE);
    if (alloc_ptr)
        alloc_ptr = NpcAiHandler_Ctor(alloc_ptr, req, mgr, mgr->cmd_slots[req->slot_index]);
    mgr->handler_slots[req->slot_index] = UIV7_AS_PTR(NpcAiHandlerObj, alloc_ptr);
    NpcAiHandler_SetPolicy(mgr->handler_slots[req->slot_index], mgr->policy_primary, 1);
    NpcAiHandler_SetPolicy(mgr->handler_slots[req->slot_index], mgr->policy_secondary, 0);
    if (!mgr->history_bufs[req->slot_index]) {
        s32 buf_bytes = 2 * NpcDataStore_GetHistoryLen(NpcDataStore_GetInstance(), UIV7_VOLATILE_S32(req->slot_index));
        alloc_ptr = NpcDataStore_AllocAligned(buf_bytes, NPC_AI_HISTORY_ALIGN);
        mgr->history_bufs[req->slot_index] = alloc_ptr;
        UiV7_CpuClear16(mgr->history_bufs[req->slot_index], buf_bytes);
    }
}

#ifdef __cplusplus
}
#endif
