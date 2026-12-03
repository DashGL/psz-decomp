// FUN_020d80f4 - readable. matched: src/arm9/FUN_020d80f4.c
/* Free a ServerBrowsing server record's key-value table and release the server object. */
#include "psz_upper_v3.h"

void SbServer_Free(SbServer **server_entry)
{
    SbServer *server = *server_entry;
    GsTable_Free(server->key_table);
    server->key_table = 0;
    GsMem_Free(server);
}
