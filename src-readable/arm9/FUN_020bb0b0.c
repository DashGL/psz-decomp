// FUN_020bb0b0 - readable. matched: src/arm9/FUN_020bb0b0.c
/* Dispatch a received network packet through the transport object's vtable slot 4. */
#include <psz_engine.h>

void NetTransport_DispatchPacket(NetTransportObj *transport, void *packet)
{
    transport->vtable->dispatch_packet(transport, packet);
}
