// FUN_020bb054 - readable. matched: src/arm9/FUN_020bb054.c
/* Build and broadcast an 8-byte wireless control packet carrying the four peer status bytes. */
#include <psz_engine_v5.h>
#pragma opt_dead_assignments off

void WmTransport_BroadcastPeerState(WmTransport *wm)
{
    WmPeerStatePkt ctrl_pkt;
    s32 peer_idx;

    ctrl_pkt.hdr[0] = 1;
    ctrl_pkt.hdr[1] = 0;
    ctrl_pkt.hdr[2] = 0;
    ctrl_pkt.hdr[3] = 0;
    ENG5_CLEAR_ARRAY(ctrl_pkt.peer_states, sizeof(ctrl_pkt.peer_states));
    ctrl_pkt.hdr[2] = WM_CTRL_PKT_CAT;
    ctrl_pkt.hdr[3] = WM_CTRL_PKT_SUB;
    ctrl_pkt.hdr[0] = WM_CTRL_PKT_WORDS;
    for (peer_idx = 0; peer_idx < WM_MAX_PEERS; peer_idx++)
        ctrl_pkt.peer_states[peer_idx] = wm->peer_states[peer_idx];
    NetBase_BroadcastPacket(&ctrl_pkt);
}
