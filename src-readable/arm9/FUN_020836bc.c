// FUN_020836bc - readable. matched: src/arm9/FUN_020836bc.c
/* Drive the boss camera state machine from its target's phase, firing shake hooks and exit/enter/update callbacks. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossCam_TickStateMachine(G8BossCamStateMachine *cam)
{
    void *target = G8BossCam_GetTarget(cam);
    if (target) {
        int phase = G8BossTarget_GetPhase(target);
        if (phase >= 0 && phase < 4)
            cam->next_state = g_G8BossCamModeMap[phase];
        if (G8BossTarget_NeedsShake(target))
            cam->trigger_shake(0x3800, 0x16);
    } else
        cam->next_state = 3;
    if (cam->next_state != -1) {
        if (cam->cur_state != cam->next_state) {
            if (cam->cur_state != -1) {
                G8BossCamStateFn exit_fn = g_G8BossCamStates[cam->cur_state].exit;
                if (exit_fn)
                    (cam->*exit_fn)();
            }
            cam->cur_state = cam->next_state;
            {
                G8BossCamStateFn enter_fn = g_G8BossCamStates[cam->cur_state].enter;
                if (enter_fn)
                    (cam->*enter_fn)();
            }
        }
        cam->next_state = -1;
    }
    if (cam->cur_state != -1) {
        G8BossCamStateFn update_fn = g_G8BossCamStates[cam->cur_state].update;
        if (update_fn)
            (cam->*update_fn)();
    }
}

#ifdef __cplusplus
}
#endif
