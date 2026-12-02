// FUN_020b48d8 - readable. matched: src/arm9/FUN_020b48d8.c
/* Clear active zone focus actor, reset default position/coord, and release active slot. */
#include <psz_shop_ui.h>

void ZoneMgr_ResetState(void)
{
    ZoneFocusActor *focus = g_ZoneMgrState.focus_actor;

    if (focus) {
        focus->focus_flag = 0;
        g_ZoneMgrState.focus_actor = 0;
    }
    g_ZoneCurrentPos = g_ZoneDefaultPos;
    AreaCoord_Reset(&g_ZoneCurrentCoord);
    g_ZoneMgrState.focus_actor = 0;
    if (g_ZoneMgrState.active_slot)
        ZoneSlot_Release(g_ZoneMgrState.active_slot, 0);
}
