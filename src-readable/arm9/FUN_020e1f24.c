// FUN_020e1f24 - readable. matched: src/arm9/FUN_020e1f24.c
/* Clear the DWC login state and step fields if the login control block is active. */
#include "psz_upper_v4.h"

void DwcLogin_ResetState(void)
{
    if (g_DwcLoginGlobals.ctrl) {
        g_DwcLoginGlobals.ctrl->state = 0;
        g_DwcLoginGlobals.ctrl->step = 0;
    }
}
