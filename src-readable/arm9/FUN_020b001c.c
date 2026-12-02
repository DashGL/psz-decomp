// FUN_020b001c - readable. matched: src/arm9/FUN_020b001c.c
/* Non-deleting destructor thunk for an inventory bag UI panel. */
#include <psz_shop_ui.h>

void *BagPanel_Dtor(void *panel)
{
    StageObjBase_Dtor(panel);
    return panel;
}
