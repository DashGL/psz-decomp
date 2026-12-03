// FUN_020ce7d0 - readable. matched: src/arm9/FUN_020ce7d0.c
/* Unlink target_op from a GPI connection's operation list and free it. */
#include "psz_upper_v2.h"

void Gpi_RemoveOperation(GpiConnection **conn_ptr, GpiOperation *target_op)
{
    GpiConnection *conn = *conn_ptr;
    GpiOperation *prev_op = 0;
    GpiOperation *walk_op = conn->operation_list;
    while (walk_op) {
        if (walk_op == target_op) {
            if (!prev_op)
                conn->operation_list = walk_op->next;
            else
                prev_op->next = target_op->next;
            Gpi_FreeOperation(conn_ptr, target_op);
            return;
        }
        prev_op = walk_op;
        walk_op = walk_op->next;
    }
}
