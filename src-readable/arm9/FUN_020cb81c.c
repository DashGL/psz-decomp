// FUN_020cb81c - readable. matched: src/arm9/FUN_020cb81c.c
/* Allocate a callback queue node and append it to the GP connection pending callback list. */
#include "psz_upper_v7.h"

s32 Gpi_AddCallback(GpiConnection **conn_ptr, GpiCallbackSlot slot, void *arg_data, GpiOperation *op, s32 is_error)
{
    GpiConnection *conn = *conn_ptr;
    GpiCallbackNode *cb_node = GsMem_Alloc(sizeof(GpiCallbackNode));
    GpiCallbackNode *last_node;
    if (!cb_node) {
        Gpi_SetErrorString(conn_ptr, g_GpiCbErrOom);
        return GP_ERR_MEMORY;
    }
    cb_node->slot = slot;
    cb_node->arg_data = arg_data;
    cb_node->op_id = UPPER7_SELECT(op, op->id, 0);
    cb_node->is_error = is_error;
    cb_node->next = 0;
    if (!conn->callback_head)
        conn->callback_head = cb_node;
    last_node = conn->callback_tail;
    if (last_node)
        last_node->next = cb_node;
    conn->callback_tail = cb_node;
    return GP_ERR_OK;
}
