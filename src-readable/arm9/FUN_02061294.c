// FUN_02061294 - readable. matched: src/arm9/FUN_02061294.c
/* Notify the parent state callback of a Multiboot request completion with a 16-bit status code. */
#include "psz_nitro_arm_v3.h"

void MBi_NotifyParentReqComplete(s32 child_aid, s32 status_code)
{
    u16 msg_code = status_code;
    MBi_InvokeParentStateCallback(child_aid, MB_COMM_PSTATE_REQ_COMPLETE, &msg_code);
}
