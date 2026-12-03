// FUN_020cf7d8 - readable. matched: src/arm9/FUN_020cf7d8.c
/* Validate a server \dpr\ delete-profile response, enqueue completion callback, and remove op. */
#include "psz_upper_v7.h"

s32 Gpi_ProcessDeleteProfile(GpiConnection **conn_ptr, GpiOperation *op, void *input_str)
{
    GpiConnection *conn = *conn_ptr;
    GpiCallbackSlot cb_slot;
    if (Gpi_CheckForError(conn_ptr, input_str, 1))
        return GP_ERR_SERVER;
    if (crt_memcmp(input_str, g_GpiCmdDeleteProfileResp, 5)) {
        Gpi_SetError(conn_ptr, GP_ERR_CODE_UNEXPECTED, g_GpiErrUnexpectedData);
        Gpi_CallErrorCallback(conn_ptr, GP_ERR_NETWORK, 1);
        return GP_ERR_NETWORK;
    }
    cb_slot.callback = op->callback.callback;
    cb_slot.user_data = op->callback.user_data;
    if (cb_slot.callback) {
        GpDeleteProfileResp *resp_arg = GsMem_Alloc(sizeof(GpDeleteProfileResp));
        if (!resp_arg) {
            Gpi_SetErrorString(conn_ptr, g_GpiProfileErrOom);
            return GP_ERR_MEMORY;
        }
        resp_arg->profile_id = conn->own_profile_id;
        resp_arg->result = GP_ERR_OK;
        {
            s32 cb_err = Gpi_AddCallback(conn_ptr, cb_slot, resp_arg, op, 0);
            if (cb_err)
                return cb_err;
        }
    }
    Gpi_RemoveOperation(conn_ptr, op);
    return GP_ERR_OK;
}
