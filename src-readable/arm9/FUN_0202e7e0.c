// FUN_0202e7e0 - readable. matched: src/arm9/FUN_0202e7e0.c
/* Populate a WcmNotifyParam struct on the stack and invoke the registered WCM notify callback. */
#include <psz_nns_arm_v2.h>

void WCMi_InvokeNotifyCallback(s32 notify_id, s32 result, s32 extra0, s32 extra1, s32 extra2)
{
    WcmNotifyParam notify;
    WcmWork *work = g_WcmWorkPtr;
    WcmNotifyCallback cb = work->notify_cb;

    if (!cb)
        return;
    notify.notify_id = notify_id;
    notify.extra0 = extra0;
    notify.extra1 = extra1;
    notify.extra2 = extra2;
    notify.result = result;
    work->notify_cb(&notify);
}
