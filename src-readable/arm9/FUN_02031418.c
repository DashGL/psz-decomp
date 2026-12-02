// FUN_02031418 - readable. matched: src/arm9/FUN_02031418.c
/* Configure the stage fade controller for a fade-out transition with a caller parameter. */
#include <psz_stage_col.h>

void StageFadeCtrl_StartWithParam(StageFadeCtrl *fade_ctrl, s32 fade_val)
{
    fade_ctrl->active = 1;
    fade_ctrl->fade_in = 0;
    fade_ctrl->use_value = 1;
    fade_ctrl->fade_value = fade_val;
}
