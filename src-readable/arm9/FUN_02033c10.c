// FUN_02033c10 - readable. matched: src/arm9/FUN_02033c10.c
/* Return the ResModelSlot for slot_id, or lazily construct and return the dummy slot. */
#include <psz_resmgr.h>

extern Camera3DRegistry g_Camera3DState;
extern ResModelSlot g_DummyModelSlot;
extern u8 g_DummyModelSlotDtorChain[];

ResModelSlot *ResMgr_GetModelSlotOrDummy(ResMgr *mgr, u32 slot_id)
{
    if (!(g_Camera3DState.guard_flags & CAMERA3D_GUARD_INIT_BIT)) {
        ResModelSlot_Ctor(&g_DummyModelSlot);
        crt_register_atexit_dtor(&g_DummyModelSlot, ResModelSlot_Dtor, g_DummyModelSlotDtorChain);
        g_Camera3DState.guard_flags |= CAMERA3D_GUARD_INIT_BIT;
    }
    if (mgr->model_slots && slot_id < mgr->model_cap && slot_id != RESMGR_HANDLE_NONE)
        return &mgr->model_slots[slot_id];
    return &g_DummyModelSlot;
}
