// FUN_020c88ac - readable. matched: src/arm9/FUN_020c88ac.c
/* Advance GP connection processing unless disconnected or given a NULL handle. */
#include "psz_upper_v2.h"

s32 Gp_Process(GpiConnection **conn_ptr)
{
    GpiConnection *conn;
    if (!conn_ptr || !(conn = *conn_ptr))
        return GP_ERR_PARAM;
    if (conn->disconnected)
        return GP_ERR_OK;
    return Gpi_ProcessConnection(conn_ptr, 0);
}
