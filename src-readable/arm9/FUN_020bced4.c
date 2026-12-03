// FUN_020bced4 - readable. matched: src/arm9/FUN_020bced4.c
/* Construct the Wi-Fi session manager, initialize DWC work memory and heap, and allocate 64 friend notice slots. */
#include "psz_game_v10.h"

G10WifiSessionMgr *WifiSessionMgr_Create(G10WifiSessionMgr *mgr, int mode, int peer_limit)
{
    int idx, rand_val;
    void *work_buf, *dwc_heap;

    G10_WifiBaseCtor(mgr);
    mgr->vtable = G10_WifiMgrVtable;
    mgr->state_1c = 0;
    mgr->sub_state_1d = 0;
    crt_clear(G10_AS_U8_PTR(mgr->send_queues), 16);
    mgr->peer_limit = peer_limit;
    mgr->prime_seed = 251;
    mgr->reserved_48 = 0;
    mgr->reserved_4c = 0;
    mgr->reserved_50 = 0;
    mgr->session_id = -1;
    G10_FriendProfileInitTemp(mgr->local_profile);
    MI_CpuFill8(mgr->local_profile, 0, sizeof(mgr->local_profile));
    mgr->region_code = 0;
    mgr->mode_byte = mode;
    mgr->local_slot = -1;
    mgr->leader_slot = 0;
    mgr->status_3868 = 0;
    mgr->active_flag = 1;
    mgr->dwc_init_res = 0;
    mgr->dwc_heap = 0;
    mgr->mtu_limit = 1021;
    mgr->key_hi = 0;
    mgr->key_lo = 0;
    mgr->key_hash = 0;
    mgr->reserved_f4c = 0;
    mgr->notice_slots = 0;
    mgr->hash_seed = 0;
    mgr->last_notice_slot = -1;
    mgr->last_notice_kind = -1;
    mgr->debounce_timer = 0;
    mgr->reserved_f60 = 0;
    G10_WifiMgrGlobalSlots[2] = mgr;
    MI_CpuFill8(mgr->area_84, 0, sizeof(mgr->area_84));
    MI_CpuFill8(mgr->area_3684, 0, sizeof(mgr->area_3684));
    MI_CpuFill8(mgr->area_3788, 0, sizeof(mgr->area_3788));
    mgr->prime_seed = G10_WifiFeatureCheckA(0) * mgr->prime_seed;
    work_buf = G10_AllocAlignedHeap(G10_WIFI_TEMP_BUF_SIZE, G10_WIFI_TEMP_BUF_ALIGN);
    mgr->dwc_init_res = G10_DwcInitWork(work_buf);
    psz_delete_array(work_buf);
    mgr->mtu_limit -= G10_WifiFeatureCheckB(0) ? 0 : 15;
    G10_WifiSyncBarrier(0);
    dwc_heap = psz_new(32);
    if (dwc_heap)
        dwc_heap = G10_WifiHeapCreate(dwc_heap, G10_WIFI_DWC_HEAP_SIZE);
    mgr->dwc_heap = dwc_heap;
    G10_DwcSetMemFunc(G10_WifiAllocCallback, G10_WifiFreeCallback);
    rand_val = G10_RandRange(255) + 1;
    G10_WifiSyncRelease(0);
    mgr->hash_seed = 17119 * rand_val;
    if ((mgr->init_flags + 1) & 1)
        G10_WifiPostInitHook();
    for (idx = 0; idx < G10_WIFI_MAX_PEERS; idx++) {
        mgr->send_queues[idx] = 0;
        mgr->recv_bufs[idx] = 0;
    }
    mgr->notice_slots = G10_HeapAllocArray(G10_WIFI_NOTICE_SLOTS, sizeof(G10FriendNoticeSlot), 0, G10_FN_PTR(G10_WifiNoticeSlotCtor), 0);
    G10_WifiResetNoticeSlots(mgr);
    rand_val = G10_RandRange(255) + 1;
    mgr->hash_seed += rand_val * (G10_WifiFeatureCheckA(0) ? 23161 : 23148);
    G10_FriendCacheInit();
    return mgr;
}
