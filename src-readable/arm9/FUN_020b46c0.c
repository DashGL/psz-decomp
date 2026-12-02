// FUN_020b46c0 - readable. matched: src/arm9/FUN_020b46c0.c
/* Release both the aura node and main effect owned by the global zone manager state. */
#include <psz_ui_v3.h>

void ZoneMgr_ReleaseAllEffects(void)
{
    void *effect;

    UIV3_RELEASE_AURA_NODE(g_ZoneMgrState.aura_node);
    effect = g_ZoneMgrState.main_effect;
    if (effect) {
        ActorEffect_Release(effect);
        g_ZoneMgrState.main_effect = 0;
    }
}
