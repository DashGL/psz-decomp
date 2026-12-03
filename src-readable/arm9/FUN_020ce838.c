// FUN_020ce838 - readable. matched: src/arm9/FUN_020ce838.c
/* Return 1 if a GPI connection has any active blocking non-type-3 operation pending. */
#include "psz_upper_v2.h"

s32 Gpi_HasBlockingOperation(GpiConnection **conn_ptr)
{
    GpiOperation *walk_op = (*conn_ptr)->operation_list;
    while (walk_op) {
        if (walk_op->blocking && walk_op->type != GP_OP_TYPE_IGNORED)
            return 1;
        walk_op = walk_op->next;
    }
    return 0;
}
