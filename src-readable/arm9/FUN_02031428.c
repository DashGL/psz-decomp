// FUN_02031428 - readable. matched: src/arm9/FUN_02031428.c
/* Configure the stage fade controller for an unparameterized fade-out transition. */
#include <psz_stage_col.h>

void StageFadeCtrl_StartFadeOut(StageFadeCtrl *fade_ctrl)
{
    fade_ctrl->active = 1;
    fade_ctrl->fade_in = 0;
    fade_ctrl->use_value = 0;
    fade_ctrl->fade_value = 0;
}
