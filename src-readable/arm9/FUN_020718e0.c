// FUN_020718e0 - readable. matched: src/arm9/FUN_020718e0.c
/* Return the global DamagePopupMgr singleton, lazily creating it if absent. */
#include <psz_action_ui.h>

DamagePopupMgr *DamagePopupMgr_GetInstance(void)
{
    if (!g_DamagePopupMgr)
        DamagePopupMgr_Create();
    return g_DamagePopupMgr;
}
