// FUN_020a4988 - readable. matched: src/arm9/FUN_020a4988.c
/* Sub-object destructor entry point for touch menu base cleanup without deallocation. */
#include <psz_ui_v2.h>

TouchMenuBase *TouchMenuBase_DtorSub(TouchMenuBase *menu)
{
    menu->vtable = g_TouchMenuBaseVtable;
    TouchMenuBase_ReleaseChildren(menu);
    TouchMenu_CleanupBase(menu);
    return menu;
}
