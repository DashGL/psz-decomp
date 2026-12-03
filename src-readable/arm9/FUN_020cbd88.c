// FUN_020cbd88 - readable. matched: src/arm9/FUN_020cbd88.c
/* Copy user credentials into a GameSpy GP connection, allocate login payload, and start the connect operation. */
#include "psz_game_v10.h"

int GpConn_ConnectUser(G10GpConn *conn, const char *nick, const char *uniquenick, const char *email,
                       const char *password, const char *authtoken, const char *challenge, const char *cdkey,
                       int unused_opt, int firewall, int blocking, int cb_fn, int cb_arg)
{
    G10GpOp *op;
    int status;
    G10GpConnInner *inner = conn->inner;
    G10GpConnectData *conn_data;

    if (inner->connect_state == G10_GP_CONNECT_STATE_DISCONN && (status = G10_GpResetConn(conn)))
        return status;
    if (inner->connect_state) {
        G10_GpSetErrorString(conn, G10_GpErrAlreadyConnected);
        return G10_GP_ERR_BAD_PARAM;
    }
    inner->use_uniquenick = 1;
    G10_GpCopyStrSafe(inner->nick, nick, G10_GP_SEARCH_NICK_MAX);
    G10_GpCopyStrSafe(inner->uniquenick, uniquenick, G10_GP_SEARCH_UNIQ_MAX);
    G10_GpCopyStrSafe(inner->email, email, G10_GP_SEARCH_EMAIL_MAX);
    G10_GpCopyStrSafe(inner->password, password, G10_GP_SEARCH_NICK_MAX);
    G10_GsStrToLower(inner->email);
    conn_data = G10_GsMalloc(G10_GP_CONNECT_DATA_SIZE);
    if (!conn_data) {
        G10_GpSetErrorString(conn, G10_GpErrOutOfMemConn);
        return G10_GP_RESULT_MEM_ERROR;
    }
    G10_MemSet(conn_data, 0, G10_GP_CONNECT_DATA_SIZE);
    conn_data->firewall = firewall;
    if (authtoken[0] && challenge[0]) {
        G10_GpCopyStrSafe(conn_data->authtoken, authtoken, G10_GP_STATUS_STR_SIZE);
        G10_GpCopyStrSafe(conn_data->partnerchallenge, challenge, G10_GP_STATUS_STR_SIZE);
    }
    if (cdkey)
        G10_GpCopyStrSafe(conn_data->cdkey, cdkey, 0x41);
    if ((status = G10_GpAddOperation(conn, G10_GP_OP_LOGIN, conn_data, &op, blocking, cb_fn, cb_arg)) == 0) {
        int conn_err = G10_GpStartConnectOp(conn, op);
        if (conn_err) {
            op->result = conn_err;
            G10_GpFailOperation(conn, op);
            GpConn_Disconnect(conn, 0);
            return conn_err;
        }
        if (op->op_id) {
            if ((status = GpConn_Process(conn, op->handle)))
                return status;
        }
        return G10_GP_RESULT_OK;
    }
    return status;
}
