// FUN_020e2940 - readable. matched: src/arm9/FUN_020e2940.c
/* Record a friend-subsystem error, notify active update callback, and clear state. */
#include "psz_upper_v6.h"

void DwcFriend_HandleError(u32 err_type, s32 err_code)
{
    if (g_DwcFriendGlobalsAlt.ctrl && err_type) {
        s32 cur_state;
        Upper6_DwcError_Set(err_type, err_code);
        cur_state = g_DwcFriendGlobalsAlt.ctrl->state;
        if (cur_state && cur_state != 2) {
            if (g_DwcFriendGlobalsAlt.ctrl->temp_buf) {
                Upper6_DwcMem_Free(DWC_MEM_TYPE_MATCH, g_DwcFriendGlobalsAlt.ctrl->temp_buf, 0);
                g_DwcFriendGlobalsAlt.ctrl->temp_buf = 0;
            }
            g_DwcFriendGlobalsAlt.ctrl->update_cb(
                err_type,
                g_DwcFriendGlobalsAlt.ctrl->list_changed,
                g_DwcFriendGlobalsAlt.ctrl->update_param);
        }
        Upper6_DwcFriend_ClearState();
    }
}
