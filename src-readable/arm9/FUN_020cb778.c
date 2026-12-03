// FUN_020cb778 - readable. matched: src/arm9/FUN_020cb778.c
/* Record fatal GP error state and enqueue the user's registered GP error callback. */
#include "psz_upper_v7.h"

void Gpi_CallErrorCallback(GpiConnection **conn_ptr, s32 err_result, s32 is_fatal)
{
    GpiConnection *conn = *conn_ptr;
    GpiCallbackSlot err_cb;
    if (!conn)
        Upper7_AssertFailed(g_GpiConnNotNullExpr, g_GpiCallbackFileName, g_GpiCallErrCbFuncName, GPI_ASSERT_ERR_CB_LINE0);
    if (err_result == GP_ERR_OK)
        Upper7_AssertFailed(g_GpiResultNotOkExpr, g_GpiCallbackFileName, g_GpiCallErrCbFuncName, GPI_ASSERT_ERR_CB_LINE1);
    if (is_fatal != 1 && is_fatal)
        Upper7_AssertFailed(g_GpiFatalBoolExpr, g_GpiCallbackFileName, g_GpiCallErrCbFuncName, GPI_ASSERT_ERR_CB_LINE2);
    if (is_fatal == 1)
        conn->fatal_error = 1;
    err_cb = conn->callbacks[0];
    if (err_cb.callback) {
        GpiErrorCbArg *cb_arg = GsMem_Alloc(sizeof(GpiErrorCbArg));
        if (cb_arg) {
            cb_arg->result = err_result;
            cb_arg->fatal = is_fatal;
            cb_arg->error_code = conn->error_code;
            cb_arg->error_string = conn->error_string;
        }
        Gpi_AddCallback(conn_ptr, err_cb, cb_arg, 0, 1);
    }
}
