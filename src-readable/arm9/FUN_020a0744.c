// FUN_020a0744 - readable. matched: src/arm9/FUN_020a0744.c
/* Run the deleting destructor for a stage interactable object and release its heap allocation. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

StageInteractBaseObj *StageInteractObj_Delete(StageInteractBaseObj *obj)
{
    UIV7_SET_VTABLE_PTR(obj, g_StageInteractVtable);
    obj->on_release();
    StageInteractBase_Dtor(obj);
    psz_delete(obj);
    return obj;
}

#ifdef __cplusplus
}
#endif
