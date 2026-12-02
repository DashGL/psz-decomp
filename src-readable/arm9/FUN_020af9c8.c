// FUN_020af9c8 - readable. matched: src/arm9/FUN_020af9c8.c
/* Self-deleting destructor thunk for a shop widget base object. */
#include <psz_shop_ui.h>

void *ShopWidgetBase_Delete(void *widget)
{
    psz_delete(widget);
    return widget;
}
