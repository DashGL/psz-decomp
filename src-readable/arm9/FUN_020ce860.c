// FUN_020ce860 - readable. matched: src/arm9/FUN_020ce860.c
/* Dispatch a GameSpy GP server response string to the matching operation handler and record any error result. */
#include "psz_game_v10.h"

int GpOp_DispatchResponse(void *conn, G10GpOp *op, const char *response)
{
    int status = 0;

    switch (op->op_type) {
    case G10_GP_OP_LOGIN:
        status = G10_GpHandleOp0(conn, op, response);
        break;
    case G10_GP_OP_NEWUSER:
        status = G10_GpHandleOp1(conn, op, response);
        break;
    case G10_GP_OP_DELPROFILE:
        status = G10_GpHandleOp5(conn, op, response);
        break;
    case G10_GP_OP_GETINFO:
        status = G10_GpHandleOp2(conn, op, response);
        break;
    case G10_GP_OP_NEWPROFILE:
        status = G10_GpHandleOp4(conn, op, response);
        break;
    case G10_GP_OP_REGISTERCDKEY:
        status = G10_GpHandleOp6(conn, op, response);
        break;
    default:
        G10_AssertFail(G10_GpAssertExprUnknownOp, G10_GpAssertMsgOp, G10_GpAssertFileOp, 0x166);
        break;
    }
    if (status)
        op->result = status;
    return status;
}
