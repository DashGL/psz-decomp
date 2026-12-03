// FUN_020ce474 - readable. matched: src/arm9/FUN_020ce474.c
//
// Allocates and queues the operation-type-specific failure callback payload
// for a failed GameSpy GP operation, forwarding its error code (and duplicate-
// login profile ID when applicable).

#include "psz_game_v10.h"

int GpOp_ReportFailure(G10GpConn *conn, G10GpOp *op)
{
    G10GpConnInner *state = conn->inner;
    G10GpCallbackPair cb;

    if (!conn)
        G10_AssertFail(G10_GpAssertConnPtr, G10_GpAssertMsgOp, G10_GpAssertFileFail, 0x22);
    if (!conn->inner)
        G10_AssertFail(G10_GpAssertConnDeref, G10_GpAssertMsgOp, G10_GpAssertFileFail, 0x23);
    if (!op)
        G10_AssertFail(G10_GpAssertOpPtr, G10_GpAssertMsgOp, G10_GpAssertFileFail, 0x24);

    cb = op->cb;
    if (cb.callback_fn) {
        switch (op->op_type) {
        case 0: {
            G10GpFailLoginArg *arg = G10_GsMalloc(0x20);
            int status;

            if (!arg) {
                G10_GpSetErrorString(conn, G10_GpErrOutOfMemFail);
                return 1;
            }
            G10_MemSet(arg, 0, 0x20);
            arg->result = op->result;
            if (state->last_error_code == G10_GP_FAIL_ERR_DUP_LOGIN) {
                arg->profile_id = state->profile_id;
                state->profile_id = 0;
            }
            status = G10_GpEnqueueCallback(conn, cb, arg, op, 0);
            if (status)
                return status;
            break;
        }
        case 1: {
            G10GpFailGenericArg *arg = G10_GsMalloc(8);
            int status;

            if (!arg) {
                G10_GpSetErrorString(conn, G10_GpErrOutOfMemFail);
                return 1;
            }
            G10_BUILTIN_CLEAR(arg, 8);
            arg->result = op->result;
            status = G10_GpEnqueueCallback(conn, cb, arg, op, 0);
            if (status)
                return status;
            break;
        }
        case 5: {
            G10GpFailGenericArg *arg = G10_GsMalloc(8);
            int status;

            if (!arg) {
                G10_GpSetErrorString(conn, G10_GpErrOutOfMemFail);
                return 1;
            }
            G10_BUILTIN_CLEAR(arg, 8);
            arg->result = op->result;
            status = G10_GpEnqueueCallback(conn, cb, arg, op, 0);
            if (status)
                return status;
            break;
        }
        case 2: {
            G10GpFailGenericArg *arg = G10_GsMalloc(0x204);
            int status;

            if (!arg) {
                G10_GpSetErrorString(conn, G10_GpErrOutOfMemFail);
                return 1;
            }
            G10_MemSet(arg, 0, 0x204);
            arg->result = op->result;
            status = G10_GpEnqueueCallback(conn, cb, arg, op, 0);
            if (status)
                return status;
            break;
        }
        case 3: {
            G10GpFailSearchArg *arg = G10_GsMalloc(0x10);
            int status;

            if (!arg) {
                G10_GpSetErrorString(conn, G10_GpErrOutOfMemFail);
                return 1;
            }
            G10_BUILTIN_CLEAR(arg, 16);
            arg->result = op->result;
            arg->more = 0;
            status = G10_GpEnqueueCallback(conn, cb, arg, op, 0);
            if (status)
                return status;
            break;
        }
        case 4: {
            G10GpFailGenericArg *arg = G10_GsMalloc(4);
            int status;

            if (!arg) {
                G10_GpSetErrorString(conn, G10_GpErrOutOfMemFail);
                return 1;
            }
            G10_BUILTIN_CLEAR(arg, 4);
            arg->result = op->result;
            status = G10_GpEnqueueCallback(conn, cb, arg, op, 0);
            if (status)
                return status;
            break;
        }
        case 6: {
            G10GpFailGenericArg *arg = G10_GsMalloc(4);
            int status;

            if (!arg) {
                G10_GpSetErrorString(conn, G10_GpErrOutOfMemFail);
                return 1;
            }
            G10_BUILTIN_CLEAR(arg, 4);
            arg->result = op->result;
            status = G10_GpEnqueueCallback(conn, cb, arg, op, 0);
            if (status)
                return status;
            break;
        }
        default:
            G10_AssertFail(G10_GpAssertExprUnknownOp, G10_GpAssertMsgOp, G10_GpAssertFileFail, 0x82);
            break;
        }
    }
    return 0;
}
