// FUN_020e170c - readable. matched: src/arm9/FUN_020e170c.c
/* Transition the DWC main state machine, saving the previous state. */
#include "psz_upper_v4.h"

void DwcMain_SetState(u32 next_state)
{
    g_DwcMainGlobals.ctrl->prev_state = g_DwcMainGlobals.ctrl->state;
    g_DwcMainGlobals.ctrl->state = next_state;
}
