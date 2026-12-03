// FUN_020d8668 - readable. matched: src/arm9/FUN_020d8668.c
/* Allocate and initialize an SbServer record and its key-value hash table for a host IP and port. */
#include "psz_upper_v9.h"

SbServer *Sb_ServerAlloc(SbServerList *slist, u32 public_ip, u16 public_port)
{
    SbServer *server = Gs_Malloc(SB_SERVER_ALLOC_SIZE);
    if (!server)
        return 0;
    server->keyvals = Gs_TableNew(SB_KEYVAL_ELEM_SIZE, SB_KEYVAL_NUM_BUCKETS, SB_KEYVAL_GROW_BY,
                                  UPPER9_FN_TO_VOID(Sb_KeyValHash), UPPER9_FN_TO_VOID(Sb_KeyValCompare),
                                  UPPER9_FN_TO_VOID(Sb_KeyValFree));
    if (!server->keyvals) {
        Gs_Free(server);
        return 0;
    }
    server->state = 0;
    server->flags = 0;
    server->next = 0;
    server->updatetime = 0;
    server->icmp_ip = 0;
    server->public_ip = public_ip;
    server->public_port = public_port;
    server->private_ip = 0;
    server->private_port = 0;
    return server;
}
