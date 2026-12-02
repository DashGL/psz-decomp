// FUN_020baf98 - readable. matched: src/arm9/FUN_020baf98.c
/* Stop the local wireless driver, return session mode to idle, and reset queues when active. */
#include <psz_engine_v2.h>

void WmSession_Stop(WmSession *session)
{
    if (session->mode) {
        WmDriver_Stop();
        session->mode = WM_MODE_IDLE;
        WmSession_ResetQueues(session);
    }
}
