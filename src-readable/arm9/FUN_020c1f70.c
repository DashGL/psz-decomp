// FUN_020c1f70 - readable. matched: src/arm9/FUN_020c1f70.c
/* Accumulate transmitted byte count for a local session packet and deliver it locally. */
#include <psz_engine_v4.h>

void LocalNetSession_DispatchPacket(NetSessionBase *session, NetPacketHdr *packet)
{
    session->tx_bytes += 4 * packet->word_len;
    NetSessionBase_DeliverPacket(session, packet);
}
