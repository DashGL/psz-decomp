// FUN_020b45e0 - readable. matched: src/arm9/FUN_020b45e0.c
/* Release and clear the global zone manager's main effect when present. */
#include <psz_ui_v3.h>

void ZoneMgr_ReleaseMainEffect(void)
{
    void *effect = g_ZoneMgrState.main_effect;

    if (effect) {
        ActorEffect_Release(effect);
        g_ZoneMgrState.main_effect = 0;
    }
}
