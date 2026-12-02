// FUN_0200d178 - readable. matched: src/arm9/FUN_0200d178.c
/* Construct a GameStateManager and allocate its Slot-0 OverlaySlot. */
#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

GameStateManager *GameStateManager_Ctor(GameStateManager *mgr)
{
    OverlaySlot *slot;

    mgr->overlay_slot = 0;
    mgr->_unk04 = 0;
    mgr->next_state = -1;
    mgr->curr_state = -1;
    mgr->prev_state = -1;
    mgr->prev_prev_state = -1;
    mgr->phase = 0;
    mgr->transition_flags = 0;
    mgr->fade_delay = 0;
    slot = (OverlaySlot *)psz_new(sizeof(OverlaySlot));
    if (slot)
        slot = OverlaySlot_Init(slot);
    mgr->overlay_slot = slot;
    return mgr;
}

#ifdef __cplusplus
}
#endif
