// FUN_020baf70 - readable. matched: src/arm9/FUN_020baf70.c
/* Reset session queues, start the local wireless driver in parent mode, and mark mode parent. */
#include <psz_engine_v2.h>

void WmSession_StartParent(WmSession *session)
{
    WmSession_ResetQueues(session);
    WmDriver_StartParent();
    session->mode = WM_MODE_PARENT;
}
