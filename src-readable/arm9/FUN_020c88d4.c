// FUN_020c88d4 - readable. matched: src/arm9/FUN_020c88d4.c
/* Register a GP callback function and user parameter for one of the 9 callback slots. */
#include "psz_upper_v2.h"

s32 Gp_SetCallback(GpiConnection **conn_ptr, s32 cb_index, u32 cb_func, u32 cb_param)
{
    GpiConnection *conn;
    if (!conn_ptr || !(conn = *conn_ptr))
        return GP_ERR_PARAM;
    if (cb_index < 0 || cb_index >= GP_CALLBACK_COUNT) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrInvalidFunc);
        return GP_ERR_PARAM;
    }
    conn->callbacks[cb_index].callback = cb_func;
    conn->callbacks[cb_index].user_data = cb_param;
    return GP_ERR_OK;
}
