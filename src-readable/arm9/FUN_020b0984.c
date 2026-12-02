// FUN_020b0984 - readable. matched: src/arm9/FUN_020b0984.c
/* Self-deleting destructor thunk for a bag UI widget. */
#include <psz_shop_ui.h>

void *BagWidget_Delete(void *widget)
{
    psz_delete(widget);
    return widget;
}
