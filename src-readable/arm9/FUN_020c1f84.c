// FUN_020c1f84 - readable. matched: src/arm9/FUN_020c1f84.c
/* Dispatch an incoming network packet to the transport object's vtable slot 4 handler. */
#include <psz_engine_ext.h>

void NetTransport_OnRecvPacket(NetTransportExt *transport, void *packet)
{
    NetTransportExtVtable *vtbl = transport->vtable;

    vtbl->on_recv(transport, packet);
}
