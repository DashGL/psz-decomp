// FUN_0207340c - readable. matched: src/arm9/FUN_0207340c.c
/* Return 1 when the network system is online and neither save I/O nor the network overlay is busy. */
#include <psz_gameplay_v3.h>

int NetSession_IsReadyForInput(void)
{
    if (Gp3_NetSystemIsOnline() == 1 && !Gp3_SaveMgrIsBusy(Gp3_SaveMgrGetInstance()) && !Gp3_NetOverlayIsBusy())
        return 1;
    return 0;
}
