// FUN_02074024 - readable. matched: src/arm9/FUN_02074024.c
/* Consume a pending network session view event, optionally writing its two argument words. */
#include <psz_gameplay_v3.h>

int NetSessionView_ConsumeEvent(NetSessionView *view, u32 *out_arg_a, u32 *out_arg_b)
{
    s32 status = 0;
    s32 pending = view->event_code;
    if (pending) {
        status = pending;
        if (out_arg_a)
            *out_arg_a = view->event_arg_a;
        if (out_arg_b)
            *out_arg_b = view->event_arg_b;
        view->event_code = 0;
    }
    return status;
}
