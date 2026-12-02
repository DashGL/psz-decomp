// FUN_020baf84 - readable. matched: src/arm9/FUN_020baf84.c
/* Reset session queues, start the local wireless driver in child mode, and mark mode child. */
#include <psz_engine_v2.h>

void WmSession_StartChild(WmSession *session)
{
    WmSession_ResetQueues(session);
    WmDriver_StartChild();
    session->mode = WM_MODE_CHILD;
}
