// FUN_020e0770 - readable. matched: src/arm9/FUN_020e0770.c
/* Start WCM connection and initiate AP association when the inet state is ready. */
#include "psz_upper_v6.h"

s32 DwcInet_ConnectAp(s32 ap_info, s32 wep_desc, s32 option, s32 arg_d, s32 arg_e)
{
    DwcInet_StartConnect();
    {
        DwcInetWork *inet_ctrl = g_DwcInetGlobalsAlt.ctrl;
        if (inet_ctrl)
            inet_ctrl->fatal_flag = 1;
    }
    {
        s32 inet_state = Upper6_DwcInet_GetState();
        if (inet_state == DWC_INET_STATE_CONNECTING)
            inet_state = Upper6_Wcm_ConnectAp(ap_info, wep_desc, option, arg_d, arg_e);
        return inet_state;
    }
}
