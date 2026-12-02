// FUN_0208eea0 - readable. matched: src/arm9/FUN_0208eea0.c
/* Return 1 when query mode 0 checks a pressed StageSwitch (bit 0 of its state byte). */
#include <psz_net.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 StageSwitch_IsPressed(StageSwitch *sw, s32 query_mode)
{
    if (query_mode == 0) {
        s32 pressed = NET_FLAG_BIT(*sw->state_ptr, STAGE_FLAG_ACTIVE);

        if (pressed)
            return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
