// FUN_020a5fdc - readable. matched: src/arm9/FUN_020a5fdc.c
/* Return the current global HUD dialog manager state word. */
#include <psz_hud_sys.h>

int HudDialogMgr_GetState(void)
{
    return g_DialogMgrRaw.dialog_state;
}
