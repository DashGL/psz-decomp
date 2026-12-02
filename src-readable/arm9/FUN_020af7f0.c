// FUN_020af7f0 - readable. matched: src/arm9/FUN_020af7f0.c
/* Deleting destructor thunk for shop UI widget type B. */
#include <psz_shop_ui.h>

void *ShopWidgetB_Delete(void *widget)
{
    ShopWidgetBase_Dtor(widget);
    psz_delete(widget);
    return widget;
}
