// FUN_020c92e4 - readable. matched: src/arm9/FUN_020c92e4.c
/* Disconnect GP, unregister its GameSpy Core task if active, free tables, and clear the handle. */
#include "psz_upper_v7.h"

void Gpi_DestroyConnection(GpiConnection **conn_ptr)
{
    GpiConnection *conn = *conn_ptr;
    Gpi_DisconnectInternal(conn_ptr, 1);
    if (GsCore_IsInitialized()) {
        GsCore_UnregisterTask(UPPER7_TO_CHAR_PTR(conn->peer_header));
        if (GsCore_IsTaskArrayEmpty() && GsCore_IsIdle())
            GsCore_Shutdown();
    }
    Gpi_ShutdownInfoCache(conn_ptr);
    GsTable_Free(conn->profiles.table);
    GsMem_Free(conn);
    *conn_ptr = 0;
}
