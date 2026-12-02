// FUN_020b4440 - readable. matched: src/arm9/FUN_020b4440.c
/* Invoke the deleting virtual destructor (vtable slot 1) on an object when non-null. */
#include <psz_ui_v3.h>

void VirtualObj_InvokeDtor(void *raw_obj)
{
    UiV3_VirtualObj *obj = raw_obj;

    if (obj)
        UIV3_DELETE_VIRTUAL(obj);
}
