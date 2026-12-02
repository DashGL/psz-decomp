// FUN_0200d1a8 - readable. matched: src/arm9/FUN_0200d1a8.c
/* Destroy a GameStateManager, releasing its Slot-0 OverlaySlot and clearing the singleton. */
#include <psz_core.h>

#define g_GameStateManager D_02101df8
extern GameStateManager *D_02101df8;

static inline void destroy_overlay_slot(OverlaySlot *slot)
{
    if (slot) {
        OverlaySlot_Dtor(slot);
        psz_delete(slot);
    }
}

GameStateManager *GameStateManager_Dtor(GameStateManager *mgr)
{
    g_GameStateManager = 0;
    if (mgr->overlay_slot) {
        destroy_overlay_slot(mgr->overlay_slot);
        mgr->overlay_slot = 0;
    }
    return mgr;
}
