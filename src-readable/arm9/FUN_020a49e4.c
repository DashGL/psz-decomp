// FUN_020a49e4 - readable. matched: src/arm9/FUN_020a49e4.c
/* Construct the touch-menu controller, bind its dual vtables, zero marker state, and register the singleton. */
#include <psz_ui_v6.h>

TouchMenuCtrlObj *TouchMenuCtrl_Ctor(TouchMenuCtrlObj *ctrl, void *parent)
{
    UiV6_UiBaseCtrlCtor(ctrl, parent);
    UiV6_TouchMenuSubCtor(&ctrl->vt_sub);
    ctrl->vt_main = g_TouchMenuVtMain;
    ctrl->vt_sub = g_TouchMenuVtSub;
    ctrl->sheet_handle = -1;
    ctrl->state_a = 0;
    ctrl->state_b = 0;
    ctrl->enabled_a = 1;
    ctrl->enabled_b = 1;
    ctrl->markers = 0;
    ctrl->marker_count = 0;
    UiV6_MemZero(ctrl->marker_flags, TOUCH_MENU_MARKER_FLAGS_BYTES);
    ctrl->extra_a = 0;
    ctrl->extra_b = 0;
    ctrl->selected_slot = -1;
    ctrl->extra_c = 0;
    ctrl->extra_d = 0;
    ctrl->extra_e = 0;
    ctrl->focus_a = -1;
    ctrl->highlight_idx = -1;
    ctrl->extra_f = 0;
    ctrl->ready_flag = 1;
    g_TouchMenuSingletonBox[0].instance = ctrl;
    return ctrl;
}
