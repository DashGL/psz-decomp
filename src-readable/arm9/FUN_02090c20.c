// FUN_02090c20 - readable. matched: src/arm9/FUN_02090c20.c
/* Return the global sub-screen HUD context pointer. */
#include <psz_msg_ui.h>

void *SubHud_GetGlobalContext(void)
{
    return g_SubHudGlobalCtx;
}
