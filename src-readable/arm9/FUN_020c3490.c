// FUN_020c3490 - readable. matched: src/arm9/FUN_020c3490.c
/* Reset an OverlaySlot to empty/idle (overlay_id = -1, loading = 0, loaded = 0). */
#include <psz_core.h>

OverlaySlot *OverlaySlot_Init(OverlaySlot *slot)
{
    slot->overlay_id = -1;
    slot->loading = 0;
    slot->loaded = 0;
    return slot;
}
