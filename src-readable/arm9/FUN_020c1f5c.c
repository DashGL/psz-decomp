// FUN_020c1f5c - readable. matched: src/arm9/FUN_020c1f5c.c
/* Destroy a NetTransport object via NetSession_Dtor, free its memory, and return receiver. */
#include <psz_engine_ext.h>

void *NetTransport_Delete(void *transport)
{
    NetSession_Dtor(transport);
    psz_delete(transport);
    return transport;
}
