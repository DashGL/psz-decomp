// FUN_020bce98 - readable. matched: src/arm9/FUN_020bce98.c
/* Reset engine subsystem B via its ARM entry point and invoke an optional completion callback. */
#include <psz_engine_ext.h>

s32 Wifi_ResetSystemB(WirelessCompletionCb done_cb)
{
    Engine_ArmResetB(0);
    if (done_cb)
        done_cb();
    return 1;
}
