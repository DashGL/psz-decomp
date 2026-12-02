// FUN_020873a8 - readable. matched: src/arm9/FUN_020873a8.c
/* Construct the save manager, bind its inventory list views, and zero-initialize save blocks. */
#include <psz_gameplay_v5.h>

SaveManager *SaveMgr_Ctor(SaveManager *mgr)
{
    SaveManagerListInitView *view = GP5_AS_SAVE_LIST_VIEW(mgr);

    SaveListView_Init4(view->list_a, view->char_inv_a, view->char_inv_b, 40, 80);
    SaveListView_Init3(view->list_b, view->char_inv_a, 40, 80);
    SaveListView_Init3(view->list_c, view->char_inv_c, CHAR_SAVE_INV_SLOTS, CHAR_SAVE_INV_SLOTS);
    SaveListView_Init3(view->list_d, view->sys_save, CHAR_SAVE_INV_SLOTS, CHAR_SAVE_INV_SLOTS);
    mgr->busy_flag = 0;
    mgr->active_slot = -1;
    CharSave_Ctor(&mgr->char_save);
    SysSave_Ctor(mgr->sys_save);
    view->flash_buf_word = 0;
    view->flash_state = 0;
    GP5_FILL_FAST_ZERO(&mgr->char_save, SAVE_CHAR_DATA_SIZE);
    CharSave_ResetProfile(&mgr->char_save);
    GP5_FILL_FAST_ZERO(mgr->sys_save, SAVE_SYS_DATA_SIZE);
    SysSave_ResetDefaults(mgr->sys_save);
    return mgr;
}
