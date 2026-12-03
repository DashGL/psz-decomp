// FUN_020ce6f4 - readable. matched: src/arm9/FUN_020ce6f4.c
/* Allocate a GP operation node, assign its monotonic operation ID, and prepend it to the list. */
#include "psz_upper_v7.h"

s32 Gpi_AddOperation(GpiConnection **conn_ptr, s32 op_type, void *op_data, GpiOperation **out_op,
                     s32 blocking, s32 callback, s32 user_param)
{
    GpiConnection *conn = *conn_ptr;
    GpiOperation *new_op = GsMem_Alloc(GP_OP_STRUCT_SIZE);
    if (!new_op) {
        Gpi_SetErrorString(conn_ptr, g_GpiOpErrOom);
        return GP_ERR_MEMORY;
    }
    new_op->type = op_type;
    new_op->data = op_data;
    new_op->blocking = blocking;
    new_op->state = 0;
    if (op_type == GP_OP_TYPE_LOGIN)
        new_op->id = 1;
    else {
        s32 *id_counter = &conn->next_op_id;
        new_op->id = (*id_counter)++;
        if (*id_counter < 2)
            *id_counter = 2;
    }
    new_op->result = GP_ERR_OK;
    new_op->callback.callback = callback;
    new_op->callback.user_data = user_param;
    new_op->next = conn->operation_list;
    conn->operation_list = new_op;
    *out_op = new_op;
    return GP_ERR_OK;
}
