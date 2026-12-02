// FUN_020bd31c - readable. matched: src/arm9/FUN_020bd31c.c
/* Meter outgoing packet bytes, stamp local AID, deliver locally, and transmit over DWC. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void DwcSession_SendPacket(DwcSessionSendCpp *session, u8 *packet)
{
    session->tx_bytes += ENG5_U32_VAL(*packet) * 4;
    packet[1] = session->GetLocalAid();
    NetBase_DeliverPacket(session, packet);
    DwcSession_TransmitMetered(session, packet);
}

#ifdef __cplusplus
}
#endif
