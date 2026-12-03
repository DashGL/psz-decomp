// FUN_020c2904 - readable. matched: src/arm9/FUN_020c2904.c
/* Finalize an async 2D cell/animation resource channel load, unpacking banks and notifying waiters. */
#include "psz_upper_v7.h"

void Res2dChannel_FinishLoad(UpperRes2dChannel *channel)
{
    if (channel) {
        if (!g_Res2dGlobalState->shutdown_flag) {
            channel->pending_flag = 0;
            channel->ready_flag = 1;
            if (channel->raw_buf) {
                if (!NnsG2d_GetUnpackedCellBank(channel->raw_buf, channel->cell_bank_proxy)) {
                    if (channel->raw_buf) {
                        psz_delete_array(channel->raw_buf);
                        channel->raw_buf = 0;
                    }
                }
            }
            if (!NnsG2d_GetUnpackedAnimBank(channel->raw_buf, &channel->anim_bank_ptr))
                channel->anim_bank_ptr = 0;
            if (Res2dChannel_IsComplete(channel))
                Res2dChannel_NotifyDone(channel);
        } else if (channel->raw_buf) {
            psz_delete_array(channel->raw_buf);
            channel->raw_buf = 0;
        }
    }
}
