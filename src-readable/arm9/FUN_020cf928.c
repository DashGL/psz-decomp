// FUN_020cf928 - readable. matched: src/arm9/FUN_020cf928.c
/* Iterate every profile in a GPI connection's hash table via visitor, returning 1 if all ran. */
#include "psz_upper_v2.h"

s32 Gpi_MapProfiles(GpiConnection **conn_ptr, GpiProfileVisitorFn visitor, void *user_data)
{
    GpiProfileMapCtx map_ctx;
    GpiConnection *conn = *conn_ptr;
    map_ctx.conn_ptr = conn_ptr;
    map_ctx.visitor = visitor;
    map_ctx.user_data = user_data;
    if (!GsTable_MapSafe2(conn->profile_table, Gpi_ProfileMapAdapter, &map_ctx))
        return 1;
    return 0;
}
