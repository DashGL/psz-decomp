// FUN_020c34d8 - readable. matched: src/arm9/FUN_020c34d8.c
/* Begin an async ARM9 overlay load into a slot, reusing a cached match or
 * unloading the previously resident overlay first. */
#include <psz_core.h>

int OverlaySlot_LoadAsync(OverlaySlot *slot, u32 overlay_id)
{
    if (slot->loading)
        return 0;
    if (slot->loaded) {
        u32 prev_id = slot->overlay_id;
        if (prev_id == overlay_id)
            return 1;
        FS_UnloadOverlay(MI_PROCESSOR_ARM9, prev_id);
        slot->loaded = 0;
    }
    if (!FS_LoadOverlayInfo(&slot->info, MI_PROCESSOR_ARM9, overlay_id))
        return 0;
    FS_InitFile(&slot->file);
    if (!FS_LoadOverlayImageAsync(&slot->info, &slot->file))
        return 0;
    slot->loading = 1;
    slot->overlay_id = overlay_id;
    return 1;
}
