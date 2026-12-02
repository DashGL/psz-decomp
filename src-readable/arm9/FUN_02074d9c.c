// FUN_02074d9c - readable. matched: src/arm9/FUN_02074d9c.c
/* Destroy, free, and null out a field stage's allocated OverlaySlot pointer. */
#include <psz_action_ui.h>

void FieldOverlay_DestroySlot(OverlaySlot **slot_ptr)
{
    OverlaySlot *slot = *slot_ptr;

    if (slot) {
        if (slot) {
            OverlaySlot_Dtor(slot);
            psz_delete(slot);
        }
        *slot_ptr = 0;
    }
}
