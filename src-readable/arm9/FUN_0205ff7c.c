// FUN_0205ff7c - readable. matched: src/arm9/FUN_0205ff7c.c
/* Return 1 if the specified Multiboot child AID is valid and ready to boot, otherwise 0. */
#include "psz_nitro_arm_v4.h"

s32 MB_CommIsBootable(u32 aid)
{
    MbParentWork *work = g_MbParentWork;
    if (work && MBi_IsValidAid(aid)) {
        work = g_MbParentWork;
        if (work->comm_state[aid - 1] == MB_COMM_PSTATE_WAIT_TO_SEND)
            return 1;
    }
    return 0;
}
