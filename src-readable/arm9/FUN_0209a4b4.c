// FUN_0209a4b4 - readable. matched: src/arm9/FUN_0209a4b4.c
/* Return the stage hit proxy pointer when non-null and marked registered (flag bit 0x20), else return 0. */
#include <psz_ui_v6.h>

StageHitProxyObj *StageHitProxy_ValidateRegistered(StageHitProxyObj *proxy)
{
    StageHitProxyObj *valid_proxy = 0;

    if (proxy) {
        u32 is_registered = UIV6_FLAG_BOOL(proxy->flags & STAGE_HIT_FLAG_REGISTERED);
        if (is_registered)
            valid_proxy = proxy;
    }
    return valid_proxy;
}
