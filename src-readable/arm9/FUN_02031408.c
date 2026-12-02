// FUN_02031408 - readable. matched: src/arm9/FUN_02031408.c
/* Configure the stage fade controller for a standard fade-in transition. */
#include <psz_stage_col.h>

void StageFadeCtrl_StartFadeIn(StageFadeCtrl *fade_ctrl)
{
    fade_ctrl->active = 1;
    fade_ctrl->fade_in = 1;
    fade_ctrl->use_value = 1;
    fade_ctrl->fade_value = 0;
}
