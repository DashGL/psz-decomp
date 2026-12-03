// FUN_020d157c - readable. matched: src/arm9/FUN_020d157c.c
/* Snapshot active GP search operations, advance each search step, and retire finished ones. */
#include "psz_upper_v9.h"

s32 Gpi_ProcessSearches(GpiConnection **conn_ptr)
{
    GpiConnection *conn = *conn_ptr;
    s32 search_count = 0;
    GpiSearchOp **pending;
    GpiSearchOp *op;
    s32 idx;
    if (conn->num_searches > 0) {
        pending = Gs_Malloc(conn->num_searches * GPI_SEARCH_PTR_SIZE);
        if (!pending) {
            Gpi_SetErrorString(conn_ptr, g_GpiSearchOomErrStr);
            return GPI_RESULT_MEM_ERR;
        }
        for (op = conn->operation_list; op; op = op->next) {
            if (op->type == GPI_OP_TYPE_SEARCH && op->state != GPI_OP_STATE_FINISHED && !op->data->processing) {
                if (search_count >= conn->num_searches)
                    Upper9_AssertFail(g_GpiSearchAssertExpr, g_GpiSearchFileStr, g_GpiSearchFuncStr, GPI_ASSERT_SEARCH_NUM_LINE);
                pending[search_count++] = op;
                op->data->processing = 1;
            }
        }
        for (idx = 0; idx < search_count; idx++) {
            s32 status = Gpi_ProcessSearch(conn_ptr, pending[idx]);
            if (status)
                pending[idx]->result = status;
        }
        for (idx = 0; idx < search_count; idx++) {
            GpiSearchData *search = pending[idx]->data;
            search->processing = 0;
            if (search->remove_pending)
                Gpi_RemoveOperation(conn_ptr, pending[idx]);
        }
        Gs_Free(pending);
    }
    return 0;
}
