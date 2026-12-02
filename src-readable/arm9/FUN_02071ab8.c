// FUN_02071ab8 - readable. matched: src/arm9/FUN_02071ab8.c
/* Copy a damage popup request into a slot, clamping amount >= 0 and duration to [30, 150]. */
#include <psz_gameplay_v5.h>

void DamagePopup_InitEntry(VolatilePopupRecord *dst_entry, const VolatilePopupRecord *src_req)
{
    s32 clamped_val;

    dst_entry->kind = src_req->kind;
    Vec3_Assign(&dst_entry->x, &src_req->x);
    clamped_val = src_req->amount;
    dst_entry->amount = clamped_val;
    if (clamped_val < 0)
        dst_entry->amount = 0;
    clamped_val = src_req->duration;
    dst_entry->duration = clamped_val;
    if (clamped_val <= 0)
        dst_entry->duration = POPUP_MIN_DURATION;
    if (dst_entry->duration >= POPUP_MAX_DURATION)
        dst_entry->duration = POPUP_MAX_DURATION;
    dst_entry->age = 0;
    dst_entry->y_offset = 0;
    dst_entry->step = POPUP_INIT_STEP;
}
