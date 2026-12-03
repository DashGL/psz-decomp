// FUN_020e28e8 - readable. matched: src/arm9/FUN_020e28e8.c
/* Install friend-sync callbacks, clear sync flags, and enter updating state. */
#include "psz_upper_v6.h"

u32 DwcFriend_StartUpdate(u32 unused_work_a, u32 unused_work_b, u32 update_cb, u32 update_param, u32 status_cb, u32 status_param, u32 delete_cb, u32 delete_param)
{
    DwcFriendWork *friend_ctrl;
    u32 next_flag;
    g_DwcFriendGlobals.ctrl->update_cb = UPPER6_TO_VOIDPTR(update_cb);
    g_DwcFriendGlobals.ctrl->update_param = update_param;
    g_DwcFriendGlobals.ctrl->status_cb = UPPER6_TO_VOIDPTR(status_cb);
    g_DwcFriendGlobals.ctrl->status_param = status_param;
    g_DwcFriendGlobals.ctrl->delete_cb = UPPER6_TO_VOIDPTR(delete_cb);
    g_DwcFriendGlobals.ctrl->delete_param = delete_param;
    g_DwcFriendGlobals.ctrl->list_changed = 0;
    g_DwcFriendGlobals.ctrl->buddy_state = 0;
    g_DwcFriendGlobals.ctrl->update_flag = 0;
    g_DwcFriendGlobals.ctrl->sync_step = 0;
    g_DwcFriendGlobals.ctrl->state = 1;
    friend_ctrl = g_DwcFriendGlobals.ctrl;
    if (!friend_ctrl->friend_list)
        friend_ctrl->update_flag++;
    friend_ctrl = g_DwcFriendGlobals.ctrl;
    next_flag = friend_ctrl->update_flag + 1;
    friend_ctrl->update_flag = next_flag;
    return next_flag;
}
