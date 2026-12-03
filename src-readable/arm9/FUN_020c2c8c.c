// FUN_020c2c8c - readable. matched: src/arm9/FUN_020c2c8c.c
/* Release a slot record's sub-handles and unregister it from the global slot manager. */
#include "psz_upper_v2.h"

void UpperSlot_TeardownAndUnregister(UpperSubObjRecord **slot_ptr)
{
    void *manager;
    UpperSlot_ReleaseSubHandles(*slot_ptr);
    manager = UpperSlotMgr_GetInstance();
    if (manager)
        UpperSlotMgr_Unregister(manager, &(*slot_ptr)->reg_anchor);
}
