// FUN_020ce764 - readable. matched: src/arm9/FUN_020ce764.c
/* Release resources owned by a GP operation (closing search socket/buffers if search) and free it. */
#include "psz_upper_v7.h"

void Gpi_DestroyOperation(GpiConnection **conn_ptr, GpiOperation *op)
{
    GpiConnection *conn = *conn_ptr;
    if (op->type == GP_OP_TYPE_SEARCH) {
        GpiSearchData *search_data = op->data;
        conn->num_searches--;
        if (conn->num_searches < 0)
            Upper7_AssertFailed(g_GpiNumSearchesExpr, g_GpiOperationFileName, g_GpiDestroyOpFuncName, GPI_ASSERT_DESTROY_OP_LINE);
        GsSocket_Shutdown(search_data->sock_fd, GS_SOCK_SHUTDOWN_BOTH);
        GsSocket_Close(search_data->sock_fd);
        GsMem_Free(search_data->buffer);
        search_data->buffer = 0;
        GsMem_Free(search_data->input_buf_alt);
        search_data->input_buf_alt = 0;
    }
    GsMem_Free(op->data);
    op->data = 0;
    GsMem_Free(op);
}
