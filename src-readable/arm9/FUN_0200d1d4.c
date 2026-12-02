// FUN_0200d1d4 - readable. matched: src/arm9/FUN_0200d1d4.c
/* Drive the 6-phase top-level Slot-0 overlay state machine (fade out, flush
 * async work, load next ov000..ov018 overlay, enter state, fade in). */
#include <psz_core.h>

#define g_GameStateTable DAT_020ebbbc
extern GameStateDesc DAT_020ebbbc[];
extern void *DAT_02101dd4;

extern void FUN_020c2d94(int, int, int);
extern void FUN_020c1988(int);
extern int FUN_020c2e38(void);
extern int FUN_020c4848(void);
extern void *FUN_02086e3c(void);
extern int FUN_020872c4(void *);
extern void FUN_020874b8(void *);
extern void FUN_020ba258(void);
extern void *FUN_020ba0bc(void);
extern int FUN_020ba234(void *);
extern void FUN_020b9f68(void *);
extern void FUN_02050db4(void);

enum GameStatePhase {
    GS_PHASE_RUNNING       = 0,
    GS_PHASE_WAIT_FADEOUT  = 1,
    GS_PHASE_TEARDOWN      = 2,
    GS_PHASE_BEGIN_LOAD    = 3,
    GS_PHASE_POLL_LOAD     = 4,
    GS_PHASE_WAIT_FADEIN   = 5
};

void GameStateManager_Update(GameStateManager *mgr)
{
    switch (mgr->phase) {
    case GS_PHASE_RUNNING:
        if (mgr->next_state != -1) {
            if (mgr->transition_flags & 2) {
                FUN_020c2d94(0, 2, 0);
                mgr->fade_delay = 3;
                mgr->phase = GS_PHASE_WAIT_FADEOUT;
                FUN_020c1988(3);
            } else
                mgr->phase = GS_PHASE_TEARDOWN;
            return;
        }
        GameStateManager_TickState(mgr, mgr->curr_state);
        break;
    case GS_PHASE_WAIT_FADEOUT:
        if (!FUN_020c2e38())
            mgr->phase = GS_PHASE_TEARDOWN;
        break;
    case GS_PHASE_TEARDOWN:
    wait_teardown: /* note: if-goto matches mwccarm loop shape (measured) */
        if (FUN_020c4848() != 1 || FUN_020872c4(FUN_02086e3c())) {
            FUN_020874b8(FUN_02086e3c());
            goto wait_teardown; /* note: if-goto matches mwccarm loop shape (measured) */
        }
        GameStateManager_ExitState(mgr, mgr->curr_state);
        while (FUN_020ba234(FUN_020ba0bc()))
            FUN_020ba258();
        FUN_020ba258();
        if (DAT_02101dd4)
            FUN_020b9f68(DAT_02101dd4);
        FUN_02050db4();
        mgr->phase = GS_PHASE_BEGIN_LOAD;
        /* fallthrough */
    case GS_PHASE_BEGIN_LOAD:
        {
            int ok = 0;
            if (mgr->overlay_slot)
                ok = OverlaySlot_LoadAsync(mgr->overlay_slot, g_GameStateTable[mgr->next_state].overlay_id);
            if (!ok)
                break;
        }
        mgr->phase = GS_PHASE_POLL_LOAD;
        /* fallthrough */
    case GS_PHASE_POLL_LOAD:
        if (mgr->overlay_slot) {
            OverlaySlot_Poll(mgr->overlay_slot);
            if (!mgr->overlay_slot->loading) {
                if (mgr->prev_state != mgr->curr_state) {
                    mgr->prev_prev_state = mgr->prev_state;
                    mgr->prev_state = mgr->curr_state;
                }
                mgr->curr_state = mgr->next_state;
                mgr->next_state = -1;
                GameStateManager_EnterState(mgr, mgr->curr_state);
                if (mgr->transition_flags & 1)
                    mgr->phase = GS_PHASE_WAIT_FADEIN;
                else
                    mgr->phase = GS_PHASE_RUNNING;
            }
        }
        break;
    case GS_PHASE_WAIT_FADEIN:
        mgr->fade_delay -= 1;
        if (!mgr->fade_delay) {
            FUN_020c2d94(0, 1, 0);
            mgr->phase = GS_PHASE_RUNNING;
        }
        break;
    }
}
