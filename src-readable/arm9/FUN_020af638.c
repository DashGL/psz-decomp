// FUN_020af638 - readable. matched: src/arm9/FUN_020af638.c
/* Deleting destructor thunk for shop UI widget type A. */
#include <psz_shop_ui.h>

void *ShopWidgetA_Delete(void *widget)
{
    ShopWidgetBase_Dtor(widget);
    psz_delete(widget);
    return widget;
}
