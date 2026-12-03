// FUN_020db76c - readable. matched: src/arm9/FUN_020db76c.c
/* Advance the WCM hardware phase one step toward idle, returning 1 when idle or -1 on fatal phase. */
#include "psz_upper_v8.h"

s32 DwcAc_StepWcmShutdown(void)
{
    switch (Upper8_WcmGetPhase()) {
    case 0:
        return 1;
    case 1:
        Upper8_WcmStepPhase1();
        break;
    case 3:
        Upper8_WcmStepPhase3();
        break;
    case 6:
        Upper8_WcmStepPhase6();
        break;
    case 9:
        Upper8_WcmStepPhase9();
        break;
    case 12:
        Upper8_WcmStepPhase12();
        break;
    case 11:
        DwcAc_SetError(0);
        return -1;
    }
    return 0;
}
