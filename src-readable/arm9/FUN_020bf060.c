// FUN_020bf060 - readable. matched: src/arm9/FUN_020bf060.c
/* Zero all fields of a 24-byte ColSlot descriptor. */
#include <psz_engine_ext.h>

void ColSlot_Clear(ColSlot *slot)
{
    slot->active = 0;
    slot->list_id = 0;
    slot->pending_free = 0;
    slot->_pad03 = 0;
    slot->generation = 0;
    slot->tag = 0;
    slot->payload = 0;
    slot->prev = 0;
    slot->next = 0;
}
