// FUN_020cc474 - readable. matched: src/arm9/FUN_020cc474.c
/* Drive the GameSpy GP login/new-user handshake state machine, verify server proof, and invoke the connect callback. */
#include "psz_arm9_final_d.h"

int FdGp_ProcessConnect(FdGpConn **conn, FdGpOperation *op, char *message)
{
    char field_buf[512], identity[82], digest[33], uniquenick[21], ns_prefix[11];
    FdGpCallback cb;
    FdGpConn *state = *conn;
    FdGpConnectData *data;
    FdGpProfile *profile;
    FdGpConnectRespArg *resp;
    const char *user_id_str = 0;
    int status;

    if (FdGp_CheckError(conn, message, 0)) {
        if (state->error_code == 262 && state->profile_id) {
            FdGp_RemoveProfileById(conn, state->profile_id);
            state->user_id = 0;
            state->profile_id = 0;
        } else if (state->error_code == 513) {
            if (FdGp_ValueForKey(message, FdGp_KeyPidErrDat, field_buf, 512))
                state->profile_id = FdCrt_Atoi(field_buf);
        }
        FdGp_SetError(conn, state->error_code, state->error_str);
        FdGp_CallErrorCb(conn, FD_GP_ERR_SERVER, 1);
        return FD_GP_ERR_SERVER;
    }

    data = op->data;
    switch (op->state) {
    case 1:
        if (crt_memcmp(message, FdGp_TagLc1Dat, 5))
            FD_GP_FATAL(conn, 1, FdGp_ErrParseConnectDat);
        if (!FdGp_ValueForKey(message, FdGp_TagChallengeDat, data->server_challenge, 128))
            FD_GP_FATAL(conn, 1, FdGp_ErrParseConnectDat);
        if (data->is_new_user) {
            status = FdGp_SendNewUser(conn, data);
            if (status)
                return status;
            op->state = 3;
        } else {
            status = FdGp_SendLogin(conn, data);
            if (status)
                return status;
            op->state = 2;
        }
        break;
    case 3:
        if (crt_memcmp(message, FdGp_TagNurDat, 5))
            FD_GP_FATAL(conn, 1, FdGp_ErrParseConnectDat);
        if (!FdGp_ValueForKey(message, FdGp_TagUserIdDat, field_buf, 512))
            FD_GP_FATAL(conn, 1, FdGp_ErrParseRespDat);
        state->user_id = FdCrt_Atoi(field_buf);
        if (!FdGp_ValueForKey(message, FdGp_TagProfileIdDat, field_buf, 512))
            FD_GP_FATAL(conn, 1, FdGp_ErrParseRespDat);
        state->profile_id = FdCrt_Atoi(field_buf);
        status = FdGp_SendLogin(conn, data);
        if (status)
            return status;
        op->state = 2;
        break;
    case 2:
        if (crt_memcmp(message, FdGp_TagLc2Dat, 5))
            FD_GP_FATAL(conn, 1, FdGp_ErrParseConnectDat);
        if (!FdGp_ValueForKey(message, FdGp_KeySessKeyDat, field_buf, 512))
            FD_GP_FATAL(conn, 1, FdGp_ErrParseRespDat);
        state->sess_key = FdCrt_Atoi(field_buf);
        if (!FdGp_ValueForKey(message, FdGp_TagUserIdDat, field_buf, 512))
            FD_GP_FATAL(conn, 1, FdGp_ErrParseRespDat);
        state->user_id = FdCrt_Atoi(field_buf);
        if (!FdGp_ValueForKey(message, FdGp_TagProfileIdDat, field_buf, 512))
            FD_GP_FATAL(conn, 1, FdGp_ErrParseRespDat);
        state->profile_id = FdCrt_Atoi(field_buf);
        if (!FdGp_ValueForKey(message, FdGp_TagUniqueNickDat, uniquenick, 21))
            uniquenick[0] = 0;
        if (!FdGp_ValueForKey(message, FdGp_KeyLoginTicketDat, state->login_ticket, 25))
            state->login_ticket[0] = 0;
        if (state->namespace_id)
            FdCrt_Sprintf(ns_prefix, FdGp_FmtNsPrefixDat, state->namespace_id);
        else
            __memcpy(ns_prefix, FdGp_EmptyStrDat, 1);
        if (data->authtoken[0])
            user_id_str = data->authtoken;
        else if (state->uniquenick[0]) {
            FdCrt_Sprintf(identity, FdGp_FmtUniqueIdentityDat, ns_prefix, state->uniquenick);
            user_id_str = identity;
        } else {
            FdCrt_Sprintf(identity, FdGp_FmtNickEmailIdentityDat, ns_prefix, state->nick, state->email);
            user_id_str = identity;
        }
        FdCrt_Sprintf(field_buf, FdGp_FmtLoginProofDat, data->password_hash, FdGp_LoginSpacesDat,
                      user_id_str, data->server_challenge, data->client_challenge, data->password_hash);
        FdGs_Md5Digest(field_buf, FdCrt_StrLen(field_buf), digest);
        if (!FdGp_ValueForKey(message, FdGp_KeyProofDat, field_buf, 512))
            FD_GP_FATAL(conn, 1, FdGp_ErrParseRespDat);
        if (FdCrt_MemCmp(digest, field_buf, 32))
            FD_GP_FATAL(conn, 264, FdGp_ErrProofMismatchDat);
        if (state->info_caching) {
            profile = FdGp_AddProfile(conn, state->profile_id);
            profile->profile_id = state->profile_id;
            profile->user_id = state->user_id;
        }
        state->connect_state = 3;
        cb = op->callback;
        if (cb.func) {
            resp = FdGs_Malloc(sizeof(FdGpConnectRespArg));
            if (!resp)
                FD_GP_OOM(conn, FdGp_ErrOomConnectDat);
            FdCrt_MemSet(resp, 0, sizeof(FdGpConnectRespArg));
            resp->profile_id = state->profile_id;
            resp->result = 0;
            FdGp_StrCopyTrunc(resp->uniquenick, uniquenick, 21);
            status = FdGp_AddCallback(conn, cb, resp, op, 0);
            if (status)
                return status;
        }
        FdGp_RemoveOperation(conn, op);
        break;
    }
    return FD_GP_OK;
}
