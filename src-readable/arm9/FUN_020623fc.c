// FUN_020623fc - readable. matched: src/arm9/FUN_020623fc.c
/* Select fixed or volatile beacon payload buffer when beacon transmission enters ready state. */
#include "psz_nitro_arm_v3.h"

void MBi_PrepareBeaconPayload(void)
{
    MBGameInfoNode *cur_node;
    if (g_MbGameInfoWork.send_state != MB_BEACON_STATE_READY)
        return;
    cur_node = g_MbGameInfoWork.cur_game;
    if (!cur_node->data_attr) {
        g_MbGameInfoWork.beacon_flag_3 = MB_BEACON_MODE_FIXED;
        g_MbGameInfoWork.send_buf_ptr = N3_BYTE_PTR(cur_node);
    } else {
        g_MbGameInfoWork.beacon_flag_3 = MB_BEACON_MODE_VOLATILE;
        g_MbGameInfoWork.send_buf_ptr = cur_node->vol_data;
    }
    g_MbGameInfoWork.send_state = MB_BEACON_STATE_SENDING;
}
