// FUN_020e1d9c - readable. matched: src/arm9/FUN_020e1d9c.c
/* Zero and initialize the global DWC login control block. */
#include "psz_upper_v6.h"

void DwcLogin_Init(DwcLoginWork *login_ctrl, s32 user_data, s32 *gp_conn, s32 product_id, s32 game_code, s32 player_name, s32 login_cb, s32 login_param)
{
    g_DwcLoginGlobalsAlt.ctrl = login_ctrl;
    MI_CpuFill8(login_ctrl, 0, DWC_LOGIN_WORK_SIZE);
    g_DwcLoginGlobalsAlt.ctrl->gp_conn = gp_conn;
    g_DwcLoginGlobalsAlt.ctrl->state = DWC_STATE_INIT;
    g_DwcLoginGlobalsAlt.ctrl->product_id = product_id;
    g_DwcLoginGlobalsAlt.ctrl->game_code = game_code;
    g_DwcLoginGlobalsAlt.ctrl->player_name = player_name;
    g_DwcLoginGlobalsAlt.ctrl->login_cb = login_cb;
    g_DwcLoginGlobalsAlt.ctrl->login_param = login_param;
    g_DwcLoginGlobalsAlt.ctrl->user_data = user_data;
}
