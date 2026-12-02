// FUN_020b11d4 - readable. matched: src/arm9/FUN_020b11d4.c
/* Sync sub-map visuals and tear down the task base without releasing secondary heap memory. */
#include <psz_ui_v2.h>

SubMapScreen *SubMapScreen_Dtor(SubMapScreen *screen)
{
    screen->vtable = g_SubMapScreenVtable;
    UiWidget_SyncVisual(screen);
    Task_Dtor(screen);
    return screen;
}
