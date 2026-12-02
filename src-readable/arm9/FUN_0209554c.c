// FUN_0209554c - readable. matched: src/arm9/FUN_0209554c.c
/* Return the active flag word from the global field HUD state, or 0 if uninitialized. */
#include <psz_msg_ui.h>

u32 UiFieldHud_GetActiveFlag(void)
{
    UiFieldHudState *hud_state = g_UiFieldHudState;

    if (hud_state)
        return hud_state->active_flag;
    return 0;
}
