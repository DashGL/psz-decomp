// FUN_020b11f0 - readable. matched: src/arm9/FUN_020b11f0.c
/* Sync sub-map visuals, tear down the task base, and release from the secondary heap. */
#include <psz_ui_v2.h>

SubMapScreen *SubMapScreen_Delete(SubMapScreen *screen)
{
    screen->vtable = g_SubMapScreenVtable;
    UiWidget_SyncVisual(screen);
    Task_Dtor(screen);
    HeapMgr_ReleaseSecondary(screen);
    return screen;
}
