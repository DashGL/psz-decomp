// FUN_020bcdb4 - readable. matched: src/arm9/FUN_020bcdb4.c
/* Construct the base network session, register it globally, and reset peer/stat state. */
#include <psz_engine_v4.h>

NetSessionBase *NetSessionBase_Ctor(NetSessionBase *session)
{
    s32 peer_idx;

    session->vtbl = ENG4_TO_PTR(g_NetSessionBaseVtbl);
    session->max_packet_words = NET_MAX_PACKET_WORDS;
    session->_unk08 = 0;
    session->protocol_ver = NET_PROTOCOL_VERSION;
    session->tx_bytes = 0;
    session->_unk18 = 0;
    g_NetSessionRoot = session;
    NetStat_ResetA(0);
    for (peer_idx = 0; peer_idx < NET_MAX_PEERS; peer_idx++)
        session->peer_active[peer_idx] = 0;
    NetStat_ResetB(0);
    return session;
}
