// FUN_02071948 - readable. matched: src/arm9/FUN_02071948.c
/* Reset a single damage popup slot to its inactive default state. */
#include <psz_action_ui.h>

void DamagePopupSlot_Reset(DamagePopupSlot *slot)
{
    slot->kind = DAMAGE_POPUP_KIND_EMPTY;
    slot->life_frames = DAMAGE_POPUP_LIFE_MAX;
    slot->world_data[3] = 0;
    slot->world_data[2] = 0;
    slot->world_data[1] = 0;
    slot->world_data[0] = 0;
    slot->y_offset = 0;
    slot->x_offset = slot->y_offset;
    slot->y_vel = DAMAGE_POPUP_INIT_Y_VEL;
}
