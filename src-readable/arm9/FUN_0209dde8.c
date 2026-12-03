// FUN_0209dde8 - readable. matched: src/arm9/FUN_0209dde8.c
/* Advance an AI combo sequence up to 3 steps while the runner is ready, or pick a random follow-up action when idle. */
#include "psz_game_v8.h"

void AiComboCtrl_Tick(G8AiComboCtrl *ctrl)
{
    int runner_state;
    G8AiRunner_Update(ctrl->brain->runner);
    runner_state = ctrl->brain->runner->state;
    if (runner_state == G8_AI_STATE_READY || runner_state == G8_AI_STATE_IDLE) {
        if (G8AiCombo_CanAdvance(ctrl) && ctrl->step_index < G8_AI_COMBO_STEP_LIMIT) {
            u8 cmd_buf[4];
            u8 aim_pos[12];
            cmd_buf[0] = g_G8AiComboHeader[0];
            cmd_buf[1] = g_G8AiComboHeader[1];
            cmd_buf[1] = G8_AS_U8(g_G8AiComboSteps[ctrl->pattern_id][ctrl->step_index]);
            if (G8AiCombo_GetAimTarget(ctrl, aim_pos)) {
                G8AiBrainCtx *brain = ctrl->brain;
                G8AiRunner_StartAimed(brain->runner, cmd_buf, aim_pos, brain->target_slot);
            } else {
                G8AiBrainCtx *brain = ctrl->brain;
                G8AiRunner_StartDirect(brain->runner, cmd_buf, brain->target_slot, 0);
            }
            ctrl->step_index++;
            return;
        }
        if (runner_state == G8_AI_STATE_IDLE) {
            ctrl->brain->combo_active = 0;
            switch (G8Rand_NextMod(3)) {
            case 0:
            case 1: {
                int delay = G8Rand_NextMod(15);
                G8AiBrainCtx *brain = ctrl->brain;
                brain->next_action = G8_AI_NEXT_ACT_SHORT;
                brain->next_delay = delay;
                break;
            }
            case 2: {
                int delay = G8Rand_NextMod(60);
                G8AiBrainCtx *brain = ctrl->brain;
                brain->next_action = G8_AI_NEXT_ACT_LONG;
                brain->next_delay = delay;
                break;
            }
            }
        }
    }
}
