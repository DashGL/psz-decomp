// FUN_020c87e0 - readable. matched: src/arm9/FUN_020c87e0.c
/* Return 1 when GameSpy Core is uninitialized or has no active flags or callbacks set. */
#include "psz_upper_v2.h"

s32 GsCore_IsIdle(void *unused_obj)
{
    GsCoreState *core = GsCore_GetContext();
    if (!core->initialized)
        return 1;
    if (core->state_flag_b || core->state_flag_e || core->state_flag_a || core->shutdown_notify || core->state_flag_c || core->state_flag_d || core->event_callback)
        return 0;
    return 1;
}
