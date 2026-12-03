// FUN_020cdec0 - readable. matched: src/arm9/FUN_020cdec0.c
/* Fetch a GameSpy GP user profile's info from local cache when allowed or issue a server request, optionally blocking. */
#include "psz_game_v10.h"

int GpProfile_GetInfo(G10GpConn *conn, int profile_id, int use_cache, int blocking, int cb_fn, int cb_arg)
{
    G10GpProfileNode *profile;
    G10GpConnInner *inner = conn->inner;
    G10GpOp *op = 0;
    G10GpCallbackPair cb;
    int *info_buf;
    int op_handle;
    int cache_allowed = 0;

    if (use_cache == 1)
        cache_allowed = 1;
    if (!inner->info_caching)
        cache_allowed = 0;
    if (cb_fn && cache_allowed && G10_GpLookupProfile(conn, profile_id, &profile) && profile->cached_info) {
        info_buf = G10_GsMalloc(G10_GP_INFO_BUF_SIZE);
        if (!info_buf) {
            G10_GpSetErrorString(conn, G10_GpErrOutOfMemInfo);
            return G10_GP_RESULT_MEM_ERROR;
        }
        G10_GpCopyCachedInfo(profile->cached_info, info_buf);
        info_buf[0] = 0;
        info_buf[1] = profile_id;
        cb.callback_fn = cb_fn;
        cb.user_data = cb_arg;
        {
            int status = G10_GpAddOperation(conn, G10_GP_OP_GETINFO, 0, &op, 1, cb_fn, cb_arg);
            if (status)
                return status;
            op_handle = op->handle;
            status = G10_GpEnqueueCallback(conn, cb, info_buf, op, 0);
            if (status)
                return status;
            G10_GpFinishOperation(conn, op);
        }
    } else {
        int status = G10_GpAddOperation(conn, G10_GP_OP_GETINFO, 0, &op, blocking, cb_fn, cb_arg);
        if (status)
            return status;
        op_handle = op->handle;
        status = G10_GpSendGetInfoReq(conn, profile_id, op_handle);
        if (status)
            return status;
    }
    if (blocking) {
        int status = GpConn_Process(conn, op_handle);
        if (status)
            return status;
    }
    return G10_GP_RESULT_OK;
}
