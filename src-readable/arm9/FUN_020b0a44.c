// FUN_020b0a44 - readable. matched: src/arm9/FUN_020b0a44.c
/* Invoke virtual slot 2 on widget when non-null. */
#include <psz_shop_ui.h>

void UiWidget_InvokeSlot2(UiWidgetObj *widget)
{
    if (widget)
        widget->vtable->slot2(widget);
}
