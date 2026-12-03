// FUN_020ce808 - readable. matched: src/arm9/FUN_020ce808.c
/* Find an operation by ID in a GPI connection's list, optionally writing it to out_op. */
#include "psz_upper_v2.h"

s32 Gpi_FindOperationById(GpiConnection **conn_ptr, GpiOperation **out_op, u32 op_id)
{
    GpiOperation *walk_op = (*conn_ptr)->operation_list;
    while (walk_op) {
        if (walk_op->id == op_id) {
            if (out_op)
                *out_op = walk_op;
            return 1;
        }
        walk_op = walk_op->next;
    }
    if (out_op)
        *out_op = 0;
    return 0;
}
