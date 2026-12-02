// FUN_020a4968 - readable. matched: src/arm9/FUN_020a4968.c
/* Tear down touch menu children and base state, then free the touch menu allocation. */
#include <psz_ui_v2.h>

TouchMenuBase *TouchMenuBase_Delete(TouchMenuBase *menu)
{
    menu->vtable = g_TouchMenuBaseVtable;
    TouchMenuBase_ReleaseChildren(menu);
    TouchMenu_CleanupBase(menu);
    psz_delete(menu);
    return menu;
}
