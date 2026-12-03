// FUN_0200d460 - readable. matched: src/arm9/FUN_0200d460.c
/* Initialize the NitroSystem sound driver singleton, sleep hooks, resource manager, capture, and players. */
#include "psz_sdk_arm_v4.h"

void NNS_SndInit(void)
{
    if (g_NnsV4SndDriver.is_init)
        return;
    g_NnsV4SndDriver.is_init = 1;
    NITRO_V4_SndInitDriver();
    g_NnsV4SndDriver.sleep_callback = SDK_V4_PTR(NNS_V4_SndStopSoundAll);
    g_NnsV4SndDriver.sleep_arg = 0;
    g_NnsV4SndDriver.wake_callback = SDK_V4_PTR(NNS_V4_SndWakeStub);
    g_NnsV4SndDriver.wake_arg = 0;
    NITRO_V4_PmAppendPreSleepCb(g_NnsV4SndSleepCallbackNode);
    NITRO_V4_PmAppendPostSleepCb(g_NnsV4SndWakeCallbackNode);
    NNS_V4_SndInitResourceMgr();
    NNS_V4_SndCaptureInit();
    NNS_V4_SndPlayerInitAll();
    g_NnsV4SndDriver.master_volume = -1;
    g_NnsV4SndDriver.initialized_flag = 1;
}
