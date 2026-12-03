// FUN_020c8898 - readable. matched: src/arm9/FUN_020c8898.c
/* Destroy an active GP connection if both the handle pointer and connection are non-NULL. */
#include "psz_upper_v2.h"

void Gp_Destroy(GpiConnection **conn_ptr)
{
    if (conn_ptr && *conn_ptr)
        Gpi_DestroyConnection(conn_ptr);
}
