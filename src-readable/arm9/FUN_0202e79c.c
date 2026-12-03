// FUN_0202e79c - readable. matched: src/arm9/FUN_0202e79c.c
/* Consume the pending WCM notification ID and dispatch the user callback with result details. */
#include <psz_nns_arm_v2.h>

void WCMi_NotifyAsyncResult(s32 result, s32 extra0, s32 extra1, s32 extra2)
{
    WcmWork *work = g_WcmWork;
    s32 notify_id = work->notify_id;

    work->notify_id = 0;
    WCMi_InvokeNotifyCallback(notify_id, result, extra0, extra1, extra2);
}
