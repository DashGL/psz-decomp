// FUN_020af62c - readable. matched: src/arm9/FUN_020af62c.c
/* Non-deleting destructor thunk for shop UI widget type A. */
#include <psz_shop_ui.h>

void *ShopWidgetA_Dtor(void *widget)
{
    ShopWidgetBase_Dtor(widget);
    return widget;
}
