// FUN_020c14f0 - readable. matched: src/arm9/FUN_020c14f0.c
/* Construct the NitroSound manager, allocate its main heap, and initialize all sound handles. */
#include <psz_engine_v5.h>

SoundMgr *SoundMgr_Ctor(SoundMgr *mgr, u32 heap_size)
{
    SoundFadeSlot *fade_cur;
    SoundOneShotSlot *oneshot_cur;
    s32 slot_idx;

    mgr->vtbl = ENG5_VTBL_PTR(g_SoundMgrVtbl);
    mgr->main_heap_buf = 0;
    mgr->bank_count = 0;
    mgr->bank_buffers = 0;
    mgr->bank_heaps = 0;
    mgr->field_18 = 0;
    mgr->bank_states = 0;
    mgr->archive_slots = 0;
    fade_cur = mgr->fade_slots;
    do {
        SoundFadeSlot_Init(fade_cur);
        fade_cur++;
    } while (fade_cur < mgr->fade_slots + SOUND_SLOT_COUNT);
    oneshot_cur = mgr->oneshot_slots;
    do {
        oneshot_cur->track_id = -1;
        oneshot_cur->active_flag = 0;
        oneshot_cur++;
    } while (oneshot_cur < mgr->oneshot_slots + SOUND_SLOT_COUNT);
    mgr->bgm_vol = SOUND_DEFAULT_VOLUME;
    mgr->se_vol = SOUND_DEFAULT_VOLUME;
    mgr->strm_vol = SOUND_DEFAULT_VOLUME;
    mgr->paused = 0;
    g_SoundMgrInstance = mgr;
    mgr->main_heap_buf = psz_new_zeroed(heap_size);
    NNS_SndInit();
    mgr->main_snd_heap = NNS_SndHeapCreate(mgr->main_heap_buf, heap_size);
    NNS_SndHandleInit(&mgr->bgm_handle);
    NNS_SndHandleInit(&mgr->se_handle);
    NNS_SndStrmHandleInit(&mgr->strm_handle);
    for (slot_idx = 0; slot_idx < SOUND_SLOT_COUNT; slot_idx++)
        NNS_SndHandleInit(&mgr->fade_slots[slot_idx].handle);
    return mgr;
}
