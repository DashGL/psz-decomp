// FUN_020cbee0 - readable. matched: src/arm9/FUN_020cbee0.c
/* Build and queue a GameSpy GP login request with MD5 challenge response and account/session metadata. */
#include "psz_arm9_final_d.h"

int FdGp_SendLogin(FdGpConn **conn, FdGpConnectData *req)
{
    FdGpConn *state = *conn;
    FdGpProfile *profile;
    char proof_src[512], identity[82], digest[33], ns_prefix[11];
    const char *password, *user_id_str;

    FdGp_GenChallenge(req->client_challenge, 32);
    password = req->partner_challenge[0] ? req->partner_challenge : state->password;
    FdGs_Md5Digest(password, FdCrt_StrLen(password), req->password_hash);
    if (state->namespace_id)
        FdCrt_Sprintf(ns_prefix, FdGp_FmtNsPrefixDat, state->namespace_id);
    else
        __memcpy(ns_prefix, FdGp_EmptyStrDat, 1);
    if (req->authtoken[0])
        user_id_str = req->authtoken;
    else if (state->uniquenick[0]) {
        FdCrt_Sprintf(identity, FdGp_FmtUniqueIdentityDat, ns_prefix, state->uniquenick);
        user_id_str = identity;
    } else {
        FdCrt_Sprintf(identity, FdGp_FmtNickEmailIdentityDat, ns_prefix, state->nick, state->email);
        user_id_str = identity;
    }
    FdCrt_Sprintf(proof_src, FdGp_FmtLoginProofDat, req->password_hash, FdGp_LoginSpacesDat,
                  user_id_str, req->client_challenge, req->server_challenge, req->password_hash);
    FdGs_Md5Digest(proof_src, FdCrt_StrLen(proof_src), digest);
    if (state->info_caching) {
        FdGp_FindProfileByNick(conn, state->nick, state->email, &profile);
        if (profile) {
            state->user_id = profile->user_id;
            state->profile_id = profile->profile_id;
        }
    }
    FdGp_AppendStr(conn, state->output_buf, FdGp_TagLoginDat);
    FdGp_AppendStr(conn, state->output_buf, FdGp_TagChallengeDat);
    FdGp_AppendStr(conn, state->output_buf, req->client_challenge);
    if (req->authtoken[0]) {
        FdGp_AppendStr(conn, state->output_buf, FdGp_TagAuthTokenDat);
        FdGp_AppendStr(conn, state->output_buf, req->authtoken);
    } else if (state->uniquenick[0]) {
        FdGp_AppendStr(conn, state->output_buf, FdGp_TagUniqueNickDat);
        FdGp_AppendStr(conn, state->output_buf, state->uniquenick);
    } else {
        FdGp_AppendStr(conn, state->output_buf, FdGp_TagUserDat);
        FdGp_AppendStr(conn, state->output_buf, state->nick);
        FdGp_AppendStr(conn, state->output_buf, FdGp_TagAtDat);
        FdGp_AppendStr(conn, state->output_buf, state->email);
    }
    if (state->user_id) {
        FdGp_AppendStr(conn, state->output_buf, FdGp_TagUserIdDat);
        FdGp_AppendInt(conn, state->output_buf, state->user_id);
    }
    if (state->profile_id) {
        FdGp_AppendStr(conn, state->output_buf, FdGp_TagProfileIdDat);
        FdGp_AppendInt(conn, state->output_buf, state->profile_id);
    }
    FdGp_AppendStr(conn, state->output_buf, FdGp_TagNamespaceIdDat);
    FdGp_AppendInt(conn, state->output_buf, state->namespace_id);
    FdGp_AppendStr(conn, state->output_buf, FdGp_TagResponseDat);
    FdGp_AppendStr(conn, state->output_buf, digest);
    if (state->firewall_flag == 1)
        FdGp_AppendStr(conn, state->output_buf, FdGp_TagFirewallDat);
    FdGp_AppendStr(conn, state->output_buf, FdGp_TagPortDat);
    FdGp_AppendInt(conn, state->output_buf, state->peer_port);
    FdGp_AppendStr(conn, state->output_buf, FdGp_TagProductIdDat);
    FdGp_AppendInt(conn, state->output_buf, state->product_id);
    FdGp_AppendStr(conn, state->output_buf, FdGp_TagGameNameDat);
    FdGp_AppendStr(conn, state->output_buf, FdGp_GameNameBufDat);
    FdGp_AppendStr(conn, state->output_buf, FdGp_TagPartnerIdDat);
    FdGp_AppendInt(conn, state->output_buf, state->partner_id);
    FdGp_AppendStr(conn, state->output_buf, FdGp_TagSdkRevDat);
    FdGp_AppendInt(conn, state->output_buf, 3);
    FdGp_AppendStr(conn, state->output_buf, FdGp_TagQuietDat);
    FdGp_AppendInt(conn, state->output_buf, state->quiet_mode_flags);
    FdGp_AppendStr(conn, state->output_buf, FdGp_TagId1Dat);
    FdGp_AppendStr(conn, state->output_buf, FdGp_TagFinalDat);
    return FD_GP_OK;
}
