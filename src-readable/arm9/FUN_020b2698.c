// FUN_020b2698 - readable. matched: src/arm9/FUN_020b2698.c
/* Construct a dungeon map-generator controller, compute its branch budget, and allocate its two sub-objects. */
#include <psz_ui_v6.h>

MapGenCtrl *MapGenCtrl_Ctor(MapGenCtrl *ctrl, MapGenSettings *settings, MapGenSource *source)
{
    void *sub_obj;

    ctrl->sub_a = 0;
    ctrl->sub_b = 0;
    ctrl->branch_budget = 0;
    ctrl->branch_used = 0;
    ctrl->settings = settings;
    if (source->room_count >= 2u)
        ctrl->branch_budget = ((source->room_count - 2u) * ctrl->settings->branch_ratio) / MAPGEN_BRANCH_ROLL_MAX;
    UiV6_MapGenInitSource(source);
    sub_obj = psz_new(MAPGEN_SUB_A_BYTES);
    if (sub_obj)
        sub_obj = UiV6_MapGenSubACtor(sub_obj, source);
    ctrl->sub_a = sub_obj;
    sub_obj = psz_new(MAPGEN_SUB_B_BYTES);
    if (sub_obj)
        sub_obj = UiV6_MapGenSubBCtor(sub_obj, source);
    ctrl->sub_b = sub_obj;
    return ctrl;
}
