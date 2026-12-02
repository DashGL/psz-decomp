// FUN_02090b9c - readable. matched: src/arm9/FUN_02090b9c.c
/* Free a sub-screen HUD object via psz_delete and return the freed pointer. */
#include <psz_msg_ui.h>

void *SubHud_DeleteSelf(void *hud_obj)
{
    psz_delete(hud_obj);
    return hud_obj;
}
