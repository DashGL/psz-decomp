// FUN_02093f3c - readable. matched: src/arm9/FUN_02093f3c.c
/* Map a StageMenuSelectDesc (mode, type_id) to a menu policy category and dispatch execution. */
#include <psz_msg_ui.h>

int StageMenu_DispatchSelect(StageMenuSelectDesc *select_desc, int extra_arg)
{
    int menu_cat = -1;
    int item_kind = select_desc->type_id;

    if (MsgUi_BoolEnum(select_desc->mode == 0)) {
        if (item_kind == 0)
            menu_cat = 0;
        else if (item_kind == 1)
            menu_cat = 1;
        else if (item_kind == 2)
            menu_cat = 2;
    } else if (item_kind == 0)
        menu_cat = 3;
    else if (AreaManager_GetRoomAttr(g_AreaManager, item_kind))
        menu_cat = 4;
    return StageMenu_ExecuteCategory(menu_cat, select_desc->entry_id, select_desc, extra_arg, 0);
}
