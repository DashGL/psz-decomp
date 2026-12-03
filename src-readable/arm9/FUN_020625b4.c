// FUN_020625b4 - readable. matched: src/arm9/FUN_020625b4.c
/* Mark the current Multiboot game-info fixed section as sent and latch its sequence number. */
#include "psz_nitro_arm_v3.h"

void MBi_MarkBeaconFixedSent(void)
{
    g_MbGameInfoWork.cur_game->fixed_flag = 1;
    g_MbGameInfoWork.beacon_seq_no = g_MbGameInfoWork.cur_game->seq_no_fixed;
    g_MbGameInfoWork.send_state = MB_BEACON_STATE_DONE;
}
