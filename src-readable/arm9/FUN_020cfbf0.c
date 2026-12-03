// FUN_020cfbf0 - readable. matched: src/arm9/FUN_020cfbf0.c
/* Register a GP search operation, start its network query, and block-process if requested. */
#include "psz_upper_v7.h"

s32 Gpi_StartSearchOperation(GpiConnection **conn_ptr, void *search_data, s32 blocking, s32 callback, s32 user_param)
{
    GpiOperation *new_op;
    s32 op_err;
    (*conn_ptr)->num_searches++;
    op_err = Gpi_AddOperation(conn_ptr, GP_OP_TYPE_SEARCH, search_data, &new_op, blocking, callback, user_param);
    if (op_err == GP_ERR_OK) {
        op_err = Gpi_StartSearch(conn_ptr, new_op);
        if (op_err == GP_ERR_OK) {
            if (!new_op->blocking || (op_err = Gpi_ProcessConnection(conn_ptr, new_op->id)) == GP_ERR_OK)
                return GP_ERR_OK;
        }
    }
    return op_err;
}
