// FUN_020e1ebc - readable. matched: src/arm9/FUN_020e1ebc.c
/* Latch a login error, notify the registered login callback, and reset login state. */
#include "psz_upper_v4.h"

void DwcLogin_HandleError(u32 err_type, s32 err_code)
{
    if (g_DwcLoginGlobals.ctrl && err_type) {
        DwcLoginWork *work;
        void (*callback)(s32, s32, void *);
        DwcError_Set(err_type, err_code);
        work = g_DwcLoginGlobals.ctrl;
        callback = work->login_cb;
        if (callback)
            callback(err_type, 0, work->login_param);
        DwcLogin_ResetState();
    }
}
