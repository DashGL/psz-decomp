// FUN_020a4810 - readable. matched: src/arm9/FUN_020a4810.c
/* Initialize a party HUD slot's 3D X-offset vector and negated facing yaw angle. */
#include <psz_hud_sys.h>

void PartyHud_GetSlotTransform(void *unused_ctx, VecFx32 *out_pos, u16 *out_yaw, int slot_idx)
{
    if (slot_idx >= 0 && slot_idx < HUD_PARTY_SLOT_COUNT) {
        out_pos->x = g_PartySlotOffsetX[slot_idx];
        out_pos->y = 0;
        out_pos->z = 0;
        *out_yaw = -FX_Atan2Idx(out_pos->x, HUD_PARTY_ANGLE_DIST);
    }
}
