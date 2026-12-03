// FUN_020c890c - readable. matched: src/arm9/FUN_020c890c.c
/* Validate GP pre-auth connect arguments and initiate connection or emit simulated callback. */
#include "psz_upper_v7.h"

s32 Gp_Connect(GpiConnection **conn_ptr, const char *auth_token, const char *partner_challenge,
               s32 firewall, s32 blocking, void (*callback)(s32 *, GpConnectResp *, s32), s32 user_param)
{
    GpiConnection *conn;
    if (!conn_ptr || !(conn = *conn_ptr))
        return GP_ERR_PARAM;
    if (!auth_token || !*auth_token)
        return GP_ERR_PARAM;
    if (!partner_challenge || !*partner_challenge)
        return GP_ERR_PARAM;
    if (!callback) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrNoCallback);
        return GP_ERR_PARAM;
    }
    if (conn->simulation) {
        GpConnectResp sim_resp = {0};
        callback(UPPER7_TO_VOIDPTR(conn_ptr), &sim_resp, user_param);
        return GP_ERR_OK;
    }
    return Gpi_ConnectInternal(conn_ptr, g_GpiEmptyString, g_GpiEmptyString, g_GpiEmptyString, g_GpiEmptyString,
                               auth_token, UPPER7_TO_S32(partner_challenge), 0, firewall, 0,
                               UPPER7_AS_CONNECT_CB(blocking), UPPER7_FN_TO_S32(callback), user_param);
}
