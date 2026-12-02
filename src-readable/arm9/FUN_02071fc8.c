// FUN_02071fc8 - readable. matched: src/arm9/FUN_02071fc8.c
/* Project a popup slot with its horizontal offset and enqueue a kind-53 HUD tag request. */
#include <psz_gameplay_v4.h>

void FieldPopup_EmitOffsetTag(FieldPopupMgr *mgr, FieldPopupSlot *slot)
{
    u32 screen_x = 0;
    u32 screen_y = 0;
    FieldPopupRequest req;

    if (Gp4_ProjectWorldToScreen(&slot->world_pos, &screen_x, &screen_y))
        return;
    GP4_POPUP_REQ_INIT(&req);
    req.kind = FIELD_POPUP_KIND_OFFSET_TAG;
    req.x = GP4_FX32_FROM_INT(screen_x - FIELD_POPUP_X_BIAS + GP4_AS_U32(slot->x_offset));
    req.y = GP4_FX32_FROM_INT(screen_y);
    if (GP4_AS_S32(req.y) >= FIELD_POPUP_Y_MAX_FX)
        req.y = FIELD_POPUP_Y_MAX_FX;
    Gp4_HudQueuePushMsg(&req, mgr->queue_handle);
}
