// FUN_020d4bc0 - readable. matched: src/arm9/FUN_020d4bc0.c
/* Look up a GT2 connection matching the given IP and port in a socket's connection hash table. */
#include "psz_upper_v3.h"

void *Gti2_FindConnection(Gti2Socket *sock, u32 remote_ip, s16 remote_port)
{
    Gti2ConnLookupKey lookup;
    void **found;
    lookup.dummy.ip = remote_ip;
    lookup.dummy.port = remote_port;
    lookup.conn_ptr = &lookup.dummy;
    found = GsTable_Lookup(sock->connections, &lookup);
    if (found)
        return *found;
    return 0;
}
