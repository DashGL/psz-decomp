// FUN_020b0a54 - readable. matched: src/arm9/FUN_020b0a54.c
/* Mark widget dirty and synchronize its visual representation. */
#include <psz_shop_ui.h>

void UiWidget_MarkDirtyAndSync(UiWidgetObj *widget)
{
    widget->flags |= UI_WIDGET_FLAG_DIRTY;
    UiWidget_SyncVisual(widget);
}
