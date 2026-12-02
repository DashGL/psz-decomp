// FUN_02090b6c - readable. matched: src/arm9/FUN_02090b6c.c
/* Construct the sub-HUD manager with default unbound slots, cleared state words, and vtable. */
#include <psz_ui_v4.h>

SubHudMgr *SubHudMgr_Ctor(SubHudMgr *mgr)
{
    mgr->vtable = g_SubHudMgrVtable;
    mgr->slot_a = SUB_HUD_MGR_SLOT_NONE;
    mgr->slot_b = SUB_HUD_MGR_SLOT_NONE;
    mgr->slot_c = SUB_HUD_MGR_SLOT_NONE;
    mgr->sound_handle = 0;
    mgr->state_a = 0;
    mgr->state_b = 0;
    mgr->target_a = SUB_HUD_MGR_SLOT_NONE;
    mgr->target_b = SUB_HUD_MGR_SLOT_NONE;
    mgr->target_c = SUB_HUD_MGR_SLOT_NONE;
    mgr->target_d = SUB_HUD_MGR_SLOT_NONE;
    mgr->aux_a = 0;
    mgr->aux_b = 0;
    mgr->active_id = SUB_HUD_MGR_SLOT_NONE;
    mgr->active_flags = 0;
    return mgr;
}
