// FUN_020a5240 - readable. matched: src/arm9/FUN_020a5240.c
/* Return the current global touch menu manager state word. */
#include <psz_hud_sys.h>

int TouchMenuMgr_GetState(void)
{
    return g_MenuMgrRaw.menu_state;
}
