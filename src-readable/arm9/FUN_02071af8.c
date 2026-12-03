// FUN_02071af8 - readable. matched: src/arm9/FUN_02071af8.c
/* Lazy-load the popup font, render all active popup slots in reverse order by kind, and expire finished timers. */
#include "psz_game_v8.h"

void PopupMgr_TickAndRender(G8PopupMgr *mgr)
{
    int slot_idx;
    if (mgr->font_handle == -1) {
        G8PopupFont_Prepare(G8PopupFont_GetBank());
        mgr->font_handle = G8PopupFont_GetHandle(G8PopupFont_GetBank());
        mgr->font_ready = 1;
    }
    G8Render2D_Begin();
    for (slot_idx = G8_POPUP_LAST_SLOT; slot_idx >= 0; slot_idx--) {
        G8PopupSlot *slot = &mgr->slots[slot_idx];
        int kind = slot->kind;
        if (kind != -1) {
            switch (kind) {
            case 4:
                G8Popup_DrawKind4(mgr, slot);
                break;
            case 5:
                G8Popup_DrawKind5(mgr, slot);
                break;
            case 8:
                G8Popup_DrawKind8(mgr, slot);
                break;
            case 6:
                G8Popup_DrawKind6(mgr, slot);
                break;
            case 7:
                G8Popup_DrawKind7(mgr, slot);
                break;
            case 9:
                G8Popup_DrawKind9(mgr, slot);
                break;
            case 10:
                G8Popup_DrawKind10(mgr, slot);
                break;
            default:
                G8Popup_DrawDefault(mgr, slot);
                break;
            }
            G8Popup_DrawCommon(mgr, slot);
            slot->timer--;
        }
        if (slot->timer <= 0)
            G8Popup_ResetSlot(slot);
    }
    G8Render2D_End();
}
