// FUN_020c89d8 - readable. matched: src/arm9/FUN_020c89d8.c
/* Validate GP profile search arguments and start a search query or fire simulated callback. */
#include "psz_upper_v7.h"

s32 Gp_ProfileSearch(GpiConnection **conn_ptr, s32 nick, s32 uniquenick, s32 email, s32 first_name,
                     s32 last_name, s32 icq_uin, s32 blocking,
                     void (*callback)(void *, s32 *, s32), s32 user_param)
{
    GpiConnection *conn;
    if (!conn_ptr || !(conn = *conn_ptr))
        return GP_ERR_PARAM;
    if (!callback) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrNoCallback);
        return GP_ERR_PARAM;
    }
    if (conn->simulation) {
        s32 sim_resp[4] = {0};
        sim_resp[2] = GP_SEARCH_SIM_MORE_FLAG;
        callback(conn_ptr, sim_resp, user_param);
        return GP_ERR_OK;
    }
    return Gpi_ProfileSearchInternal(conn_ptr, nick, uniquenick, email, first_name, last_name, icq_uin, 0,
                                     blocking, UPPER7_FN_TO_VOIDPTR(callback), user_param);
}
