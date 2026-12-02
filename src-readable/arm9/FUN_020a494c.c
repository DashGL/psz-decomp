// FUN_020a494c - readable. matched: src/arm9/FUN_020a494c.c
/* Tear down touch menu children and base state without releasing the object allocation. */
#include <psz_ui_v2.h>

TouchMenuBase *TouchMenuBase_Dtor(TouchMenuBase *menu)
{
    menu->vtable = g_TouchMenuBaseVtable;
    TouchMenuBase_ReleaseChildren(menu);
    TouchMenu_CleanupBase(menu);
    return menu;
}
