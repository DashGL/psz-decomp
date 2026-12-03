// FUN_020d4b84 - readable. matched: src/arm9/FUN_020d4b84.c
/* Compute the hash bucket index for a GT2 connection from its IP and port. */
#include "psz_upper_v3.h"

u32 Gti2_HashConnection(Gti2Connection **conn_entry, u32 num_buckets)
{
    Gti2Connection *conn = *conn_entry;
    return (conn->ip * UPPER_TO_U32(conn->port)) % num_buckets;
}
