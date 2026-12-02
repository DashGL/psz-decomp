// FUN_020c3588 - readable. matched: src/arm9/FUN_020c3588.c
/* Reset all fade counters and zero main/sub palette state blocks in PaletteFadeCtrl. */
#include <psz_engine_v3.h>

void PaletteFade_Reset(PaletteFadeCtrl *ctrl)
{
    ctrl->fade_flags = 0;
    ctrl->fade_target = 0;
    ctrl->fade_step = 0;
    ctrl->fade_phase = 0;
    MI_CpuFill8(ctrl->main_pal_state, 0, FADE_MAIN_STATE_BYTES);
    MI_CpuFill8(ctrl->sub_pal_state, 0, FADE_SUB_STATE_BYTES);
}
