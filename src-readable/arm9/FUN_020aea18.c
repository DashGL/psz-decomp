// FUN_020aea18 - readable. matched: src/arm9/FUN_020aea18.c
/* Deleting destructor thunk for a stage shop prop object. */
#include <psz_shop_ui.h>

void *ShopProp_Delete(void *prop)
{
    StageObjBase_Dtor(prop);
    psz_delete(prop);
    return prop;
}
