// FUN_0205ffd0 - readable. matched: src/arm9/FUN_0205ffd0.c
/* Record a parent Multiboot response code for a child AID when the child is in the expected state. */
#include "psz_nitro_arm_v5.h"

s32 MB_CommResponseRequest(s32 aid, u32 req_type)
{
    s16 resp_code;
    s32 expected_state;
    OSIntrMode prev_irq = OS_DisableInterrupts();
    switch (req_type) {
    case 0:
        expected_state = MB_COMM_PSTATE_BOOT_STARTABLE;
        resp_code = MB_COMM_RESPONSE_PROCEED;
        break;
    case 1:
        expected_state = MB_COMM_PSTATE_BOOT_STARTABLE;
        resp_code = MB_COMM_RESPONSE_KICK;
        break;
    case 2:
        expected_state = MB_COMM_PSTATE_MEMBER_FULL;
        resp_code = MB_COMM_RESPONSE_ACCEPT;
        break;
    case 3:
        expected_state = MB_COMM_PSTATE_REQUESTED;
        resp_code = MB_COMM_RESPONSE_BOOT;
        break;
    default:
        OS_RestoreInterrupts(prev_irq);
        return 0;
    }
    if (g_MbParentWork && MBi_IsValidChildAid(aid)) {
        if (g_MbParentWork->child_state[aid - 1] == expected_state) {
            g_MbParentWork->child_response[aid - 1] = resp_code;
            OS_RestoreInterrupts(prev_irq);
            return 1;
        }
    }
    OS_RestoreInterrupts(prev_irq);
    return 0;
}
