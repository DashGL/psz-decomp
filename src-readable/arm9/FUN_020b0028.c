// FUN_020b0028 - readable. matched: src/arm9/FUN_020b0028.c
/* Deleting destructor thunk for an inventory bag UI panel. */
#include <psz_shop_ui.h>

void *BagPanel_Delete(void *panel)
{
    StageObjBase_Dtor(panel);
    psz_delete(panel);
    return panel;
}
