// FUN_02071bcc - readable. matched: src/arm9/FUN_02071bcc.c
/* Advance a damage popup slot's vertical bounce offset and damp positive velocity. */
#include <psz_action_ui.h>

void DamagePopupSlot_StepBounce(DamagePopupMgr *mgr, DamagePopupSlot *popup)
{
    popup->y_offset = popup->y_offset - popup->y_vel;
    if (popup->y_vel > 0)
        popup->y_vel--;
}
