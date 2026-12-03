// FUN_020cfd7c - readable. matched: src/arm9/FUN_020cfd7c.c
/* Initialize a type-9 GPI transfer with sender and reason, then start the transfer. */
#include "psz_upper_v2.h"

s32 Gpi_SendTransferRevoke(void *conn_ptr, s32 sender_id, s32 reason_code, s32 blocking, s32 callback, s32 user_data)
{
    GpiTransfer *xfer;
    s32 status = Gpi_InitTransfer(conn_ptr, &xfer, GP_OP_TYPE_TRANSFER);
    if (status)
        return status;
    xfer->sender_id = sender_id;
    xfer->reason_code = reason_code;
    status = Gpi_StartTransfer(conn_ptr, xfer, blocking, callback, user_data);
    if (status)
        return status;
    return GP_ERR_OK;
}
