// FUN_020e7be8 - readable. matched: src/arm9/FUN_020e7be8.c
/* Close the GT2 connection for a peer profile ID, or drop its match table slot. */
#include "psz_upper_v6.h"

s32 DwcMatch_DisconnectPeerByPid(s32 profile_id)
{
    s32 *conn_slot;
    Upper6_DwcMatch_GetCtrl()->new_client_pid = profile_id;
    conn_slot = DwcConn_GetSlotByProfileId(profile_id, Upper6_DwcMatch_GetCtrl()->num_clients + 1);
    if (conn_slot) {
        Upper6_DwcMatch_GetCtrl()->close_state = DWC_MATCH_CLOSE_SINGLE;
        Upper6_Gt2_CloseConnection(*conn_slot);
        Upper6_DwcMatch_GetCtrl()->close_state = DWC_MATCH_CLOSE_IDLE;
        return 1;
    }
    DwcMatch_RemoveByProfileId(profile_id, Upper6_DwcMatch_GetCtrl()->num_clients + 1);
    return 0;
}
