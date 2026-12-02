// FUN_020bce84 - readable. matched: src/arm9/FUN_020bce84.c
/* Reset engine subsystem A via its ARM entry point and invoke an optional completion callback. */
#include <psz_engine_ext.h>

s32 Wifi_ResetSystemA(WirelessCompletionCb done_cb)
{
    Engine_ArmResetA(0);
    if (done_cb)
        done_cb();
    return 1;
}
