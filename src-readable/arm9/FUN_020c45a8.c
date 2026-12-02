// FUN_020c45a8 - readable. matched: src/arm9/FUN_020c45a8.c
/* Reset engine task subsystem via its ARM entry point and invoke an optional completion callback. */
#include <psz_engine_ext.h>

s32 TaskSystem_Reset(WirelessCompletionCb done_cb)
{
    Engine_ArmResetA(0);
    if (done_cb)
        done_cb();
    return 1;
}
