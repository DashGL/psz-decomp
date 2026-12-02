// FUN_02033b58 - readable. matched: src/arm9/FUN_02033b58.c
/* Drain the child instance chain attached to a ResModelSlotNode if present. */
#include <psz_resmgr.h>

void ResModelSlot_DrainChildren(ResModelSlotNode *slot)
{
    void *child_chain = slot->child;

    if (child_chain)
        ModelInstance_DrainChain(child_chain);
}
