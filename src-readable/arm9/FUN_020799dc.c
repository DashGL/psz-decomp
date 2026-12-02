// FUN_020799dc - readable. matched: src/arm9/FUN_020799dc.c
/* Construct a type-4 field box/trigger object, optionally bind its condition, and register its position. */
#include <psz_game_v6.h>

G6FieldBoxObj *FieldBox_Ctor(G6FieldBoxObj *box, void *source_desc)
{
    VecFx32 box_pos;
    void *data_mgr;

    FieldObj_BaseCtor(box, source_desc, 4);
    box->vtable_main = g_FieldBoxVtblMain;
    box->params = box->source->param_ptr;
    box->owner_handle = G6_AS_S32(FieldObj_GetLinkHandle(box));
    box->box_state = 0;
    box->link_cond = 0;
    box->aux_id = -1;
    box->box_flags = 0;
    if (box->source->init_mode == 1) {
        void *cond_mem = psz_new(8);
        if (cond_mem)
            cond_mem = FieldCond_Init(cond_mem, box->params, box->params->link_mode, 1);
        box->link_cond = cond_mem;
    }
    FieldBox_RefreshState(box);
    data_mgr = g_FieldDataMgr;
    FieldObj_GetWorldPos(&box_pos, box);
    StageData_RegisterBoxPos(data_mgr, &box_pos);
    return box;
}
