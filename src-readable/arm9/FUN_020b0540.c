// FUN_020b0540 - readable. matched: src/arm9/FUN_020b0540.c
/* Self-deleting destructor thunk for an item bag object. */
#include <psz_shop_ui.h>

void *ItemBag_Delete(void *bag)
{
    psz_delete(bag);
    return bag;
}
