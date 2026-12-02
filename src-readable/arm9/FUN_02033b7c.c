// FUN_02033b7c - readable. matched: src/arm9/FUN_02033b7c.c
/* Invoke virtual slot 3 update on the optional child owned by a ResModelSlotNode. */
#include <psz_resmgr.h>

void ResModelSlot_UpdateChild(ResModelSlotNode *slot)
{
    ResChildHolder *holder = slot->child;

    if (holder) {
        ResChildVtable *vtbl = holder->vtable;
        vtbl->update(holder);
    }
}
