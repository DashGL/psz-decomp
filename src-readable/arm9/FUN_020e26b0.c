// FUN_020e26b0 - readable. matched: src/arm9/FUN_020e26b0.c
/* Initialize the DWC friend-manager control block, bind the friend list buffer, and clear all entries. */
#include "psz_upper_v9.h"

void DwcFriend_Init(DwcFriendControl *ctrl, void *gp_conn, void *player_name, DwcFriendSlot *friend_list, s32 friend_list_len)
{
    s32 idx;
    g_DwcFriendGlobal.ctrl = ctrl;
    ctrl->state = 0;
    g_DwcFriendGlobal.ctrl->gp_conn = gp_conn;
    g_DwcFriendGlobal.ctrl->_f08 = 0;
    {
        DwcFriendControl *active = g_DwcFriendGlobal.ctrl;
        active->_f0c = 0;
        active->_f10 = 0;
        active->friend_list_len = friend_list_len;
    }
    g_DwcFriendGlobal.ctrl->friend_list = friend_list;
    g_DwcFriendGlobal.ctrl->buddy_update_idx = 0;
    g_DwcFriendGlobal.ctrl->dirty = 0;
    g_DwcFriendGlobal.ctrl->buddy_update_state = 0;
    g_DwcFriendGlobal.ctrl->_pad1f = 0;
    g_DwcFriendGlobal.ctrl->_f20 = 0;
    g_DwcFriendGlobal.ctrl->_f24 = 0;
    g_DwcFriendGlobal.ctrl->player_name = player_name;
    g_DwcFriendGlobal.ctrl->_f2c = 0;
    g_DwcFriendGlobal.ctrl->_f30 = 0;
    g_DwcFriendGlobal.ctrl->_f34 = 0;
    g_DwcFriendGlobal.ctrl->_f38 = 0;
    g_DwcFriendGlobal.ctrl->_f3c = 0;
    g_DwcFriendGlobal.ctrl->_f40 = 0;
    g_DwcFriendGlobal.ctrl->_f44 = 0;
    g_DwcFriendGlobal.ctrl->_f48 = 0;
    g_DwcFriendGlobal.ctrl->_f4c = 0;
    g_DwcFriendGlobal.ctrl->_f50 = 0;
    g_DwcFriendGlobal.ctrl->_f54 = 0;
    g_DwcFriendGlobal.ctrl->_f58 = 0;
    g_DwcFriendGlobal.ctrl->_f5c = 0;
    for (idx = 0; idx < friend_list_len; idx++)
        DwcAcc_ClearFriendData(&g_DwcFriendGlobal.ctrl->friend_list[idx], 0);
}
