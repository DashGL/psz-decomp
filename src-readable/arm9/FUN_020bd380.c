// FUN_020bd380 - readable. matched: src/arm9/FUN_020bd380.c
/* Stamp local AID on a packet, deliver locally, and transmit unmetered over DWC. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void DwcSession_SendPacketUnmetered(DwcSessionSendCpp *session, u8 *packet)
{
    packet[1] = session->GetLocalAid();
    NetBase_DeliverPacket(session, packet);
    DwcSession_TransmitRaw(session, packet);
}

#ifdef __cplusplus
}
#endif
