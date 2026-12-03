// FUN_02062850 - readable. matched: src/arm9/FUN_02062850.c
/* Rotate to the next allowed wireless channel different from the current channel if available. */
#include "psz_nitro_arm_v3.h"

s32 MBi_SelectNextChannel(MBChannelWork *chan_work)
{
    u32 allowed_mask = WM_GetAllowedChannel();
    u16 step;
    u16 init_chan;
    u16 next_chan;

    if (!allowed_mask)
        return FALSE;
    init_chan = chan_work->current_channel;
    next_chan = init_chan;
    for (step = 0; step < 16; step++, next_chan = N3_U16(next_chan == 16 ? 1 : next_chan + 1)) {
        if ((allowed_mask & (1u << (next_chan - 1))) && init_chan != next_chan) {
            chan_work->current_channel = next_chan;
            break;
        }
    }
    return TRUE;
}
