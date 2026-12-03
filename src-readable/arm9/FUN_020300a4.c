// FUN_020300a4 - readable. matched: src/arm9/FUN_020300a4.c
/* Handle WM DCF send-done indication by recording result, notifying idle on success, and waking waiter. */
#include "psz_arm_tail_v1.h"

void WCMi_DcfSendDoneCallback(At1WcmIndMessage *message)
{
    if (message->api_id == WCM_IND_DCF_SEND_DONE) {
        g_WcmWorkWords[9] = message->err_code;
        if (!message->err_code)
            WCMi_NotifyDcfSendIdle();
        OS_WakeupThreadDirect(g_WcmDcfWaitQueue);
    }
}
