// FUN_020af7e4 - readable. matched: src/arm9/FUN_020af7e4.c
/* Non-deleting destructor thunk for shop UI widget type B. */
#include <psz_shop_ui.h>

void *ShopWidgetB_Dtor(void *widget)
{
    ShopWidgetBase_Dtor(widget);
    return widget;
}
