// FUN_02071cbc - readable. matched: src/arm9/FUN_02071cbc.c
/* Project a popup slot to screen space and enqueue a kind-11 status HUD popup request. */
#include <psz_gameplay_v4.h>

void FieldPopup_EmitStatusA(FieldPopupMgr *mgr, FieldPopupSlot *slot)
{
    u32 screen_x = 0;
    u32 screen_y = 0;
    FieldPopupRequest req;

    if (Gp4_ProjectWorldToScreen(&slot->world_pos, &screen_x, &screen_y))
        return;
    GP4_POPUP_REQ_INIT(&req);
    req.kind = FIELD_POPUP_KIND_STATUS_A;
    req.x = GP4_FX32_FROM_INT(screen_x - FIELD_POPUP_X_BIAS);
    req.y = GP4_FX32_FROM_INT(screen_y);
    if (GP4_AS_S32(req.y) >= FIELD_POPUP_Y_MAX_FX)
        req.y = FIELD_POPUP_Y_MAX_FX;
    Gp4_HudQueuePushMsg(&req, mgr->queue_handle);
}
