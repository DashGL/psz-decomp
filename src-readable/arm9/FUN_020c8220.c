// FUN_020c8220 - readable. matched: src/arm9/FUN_020c8220.c
/* Invoke the global GameSpy Core event callback if registered and return a boolean status. */
#include "psz_upper_v2.h"

s32 GsCore_InvokeCallback(void *unused_obj, s32 arg_a, s32 arg_b, s32 arg_c, s32 arg_d)
{
    GsCoreState *core = GsCore_GetContext();
    s32 (*event_cb)(s32, s32, s32, s32, void *) = core->event_callback;
    if (event_cb)
        return event_cb(arg_a, arg_b, arg_c, arg_d, core->callback_param) != 0;
    return 0;
}
