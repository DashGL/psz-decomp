// FUN_020aea0c - readable. matched: src/arm9/FUN_020aea0c.c
/* Non-deleting destructor thunk for a stage shop prop object. */
#include <psz_shop_ui.h>

void *ShopProp_Dtor(void *prop)
{
    StageObjBase_Dtor(prop);
    return prop;
}
