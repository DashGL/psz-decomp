// FUN_0201c8fc - readable. matched: src/arm9/FUN_0201c8fc.c
/* Spin-wait until any active asynchronous G3D display-list DMA transfer completes. */
#include <psz_sdk_arm_v2.h>

void NNS_G3dGeWaitSendDL(void)
{
    while (NNSi_G3dGeIsDmaActive()) {}
}
