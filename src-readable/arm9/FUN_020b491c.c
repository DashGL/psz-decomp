// FUN_020b491c - readable. matched: src/arm9/FUN_020b491c.c
/* Return nonzero when the global zone manager has an aura node and its main effect is visible. */
#include <psz_ui_v3.h>

u32 ZoneMgr_IsMainEffectVisible(void)
{
    u32 visible = 0;

    if (g_ZoneMgrState.aura_node && g_ZoneMgrState.main_effect)
        visible = AuraFxOwner_IsChildVisible(g_ZoneMgrState.main_effect);
    return visible;
}
