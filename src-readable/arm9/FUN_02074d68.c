// FUN_02074d68 - readable. matched: src/arm9/FUN_02074d68.c
/* Load the Slot-1 enemy/boss overlay (ov019..ov031) for a stage and area type
 * from g_StageOverlayTable[stage_id][area_type]. */
#include <psz_core.h>

#define g_StageOverlayTable DAT_020f2740
extern int DAT_020f2740[][3];

void FieldOverlay_LoadStageOverlay(OverlaySlot **out_slot, int stage_id, int area_type)
{
    int overlay_id = g_StageOverlayTable[stage_id][area_type];

    if (overlay_id != -1) {
        OverlaySlot *slot = psz_new(sizeof(OverlaySlot));
        if (slot)
            slot = OverlaySlot_Init(slot);
        *out_slot = slot;
        OverlaySlot_LoadAsync(slot, overlay_id);
    }
}
