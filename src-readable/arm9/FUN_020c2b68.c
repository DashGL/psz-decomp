// FUN_020c2b68 - readable. matched: src/arm9/FUN_020c2b68.c
/* Tear down a slot record, delete its heap object if present, and clear the pointer. */
#include "psz_upper_v2.h"

UpperSubObjRecord **UpperSlot_ReleaseAndClear(UpperSubObjRecord **slot_ptr)
{
    UpperSubObjRecord *record;

    UpperSlot_TeardownAndUnregister(slot_ptr);
    record = *slot_ptr;
    if (record) {
        /* note: doubled null check preserves twin branch layout */
        if (record)
            psz_delete(record);
        *slot_ptr = 0;
    }
    return slot_ptr;
}
