// FUN_020c979c - readable. matched: src/arm9/FUN_020c979c.c
/* Drive one tick of the GameSpy GP connection state machine, polling sockets, reaping failed ops, and flushing callbacks. */
#include "psz_game_v10.h"

int GpConn_Process(G10GpConn *conn, int wait_op)
{
    int status = 0;
    G10GpConnInner *inner = conn->inner;
    G10GpOp *op;
    int keep_waiting;
    int flush_status;

    if (G10_AS_U32(inner->connect_state) > G10_GP_CONNECT_MAX_STATE)
        G10_AssertFail(G10_GpAssertConnState, G10_GpAssertMsgProcess, G10_GpAssertFileProcess, 0x1de);
    if (inner->connect_state == G10_GP_CONNECT_STATE_CONNECTING) {
        do {
            status = G10_GpCheckConnectStep(conn);
            keep_waiting = (status == 0 && wait_op != 0 && inner->connect_state == G10_GP_CONNECT_STATE_CONNECTING);
            if (keep_waiting)
                G10_GsSleepMs(G10_GP_SLEEP_STEP_MS);
        } while (keep_waiting);
        if (status) {
            if (G10_GpFindOperation(conn, &op, 1))
                op->result = G10_GP_RESULT_NET_ERROR;
            else
                G10_AssertFail(G10_GpAssertFindOp, G10_GpAssertMsgProcess, G10_GpAssertFileProcess, 0x204);
        }
    }
    if (inner->connect_state == 3 || inner->connect_state == 2 || inner->connect_state == 5) {
        if (!status)
            status = G10_GpProcessMainSock(conn);
        if (!status)
            status = G10_GpProcessPeers(conn);
    }
    if (!status)
        status = G10_GpProcessTransfers(conn);
    op = inner->op_list;
    while (op) {
        if (op->result) {
            G10_GpFailOperation(conn, op);
            {
                G10GpOp *cur = op;
                op = op->next;
                G10_GpFinishOperation(conn, cur);
            }
        } else
            op = op->next;
    }
    flush_status = GpCallback_FlushQueue(conn, wait_op);
    if (flush_status)
        return flush_status;
    if (inner->disconnect_flag) {
        G10_GpDisconnect(conn, 0);
        G10_GpResetConn(conn);
    }
    return status;
}
