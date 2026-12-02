// FUN_020c1f50 - readable. matched: src/arm9/FUN_020c1f50.c
/* Run NetSession base destruction on a transport object without freeing it and return receiver. */
#include <psz_engine_ext.h>

void *NetTransport_Dtor(void *transport)
{
    NetSession_Dtor(transport);
    return transport;
}
