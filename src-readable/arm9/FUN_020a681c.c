// FUN_020a681c - readable. matched: src/arm9/FUN_020a681c.c
//
// Updates the Visual Chat shortcut-list screen each frame: renders dragged
// preview tiles, refreshes dirty VRAM card slots, updates hover hints and
// quick-slot badges, and dispatches click/back actions across modes 0..3.

#include "psz_arm9_final_c.h"

void ShortcutUi_Update(FcShortcutScreen *scr)
{
    FcOamAttr8 drag_oam[2];
    FcUiDrawSprite draw1, draw2, draw3, draw4;
    u16 touch_xy[2];
    int row, idx, tile, prev_hover, hint_id, slot_idx;
    void *scratch_buf, *panel;
    u8 *entry;

    if (scr->drag_active_id >= 0) {
        touch_xy[1] = 0;
        touch_xy[0] = 0;
        if (FC_TouchReadPoint(touch_xy + 1, touch_xy)) {
            int base_y, base_x, delta_y;
            row = scr->drag_btn_id - 7;
            base_y = 48 * row + 36;
            base_x = 108;
            base_x += touch_xy[1] - scr->drag_origin_x;
            delta_y = touch_xy[0] - scr->drag_origin_y;
            for (idx = 0; idx < 2; idx++) {
                tile = (29 * 4096 + ((idx + 2 * row) * 4096) / 2) / 128;
                FC_OamInitAttr(drag_oam + idx, base_x + 64 * idx, base_y + delta_y, 0, 0, 0, 0, 0xc0000000U, 0, tile, 0, 0);
            }
            FC_OamSubmitArray(FC_SubOamMgrUnk, drag_oam, 2);
        }
    }

    FC_OamSubmitArray(FC_SubOamMgrUnk, scr->oam_slots, 6);
    FC_UiDrawSpriteSubmit(&scr->cursor_spr, scr->sheet_handle);
    if (scr->closed_flag)
        return;

    switch (FC_AS_UINT(scr->screen_mode)) {
    case 0:
        FC_ShortcutTickMode0(scr);
        break;
    case 1:
    case 2:
    case 3:
        if (scr->drag_state == 1 && scr->sub_mode == 2) {
            row = FC_PictoPendingSlotUnk[1] - scr->list_ctrl->top_row;
            if (row >= 0 && row < 3) {
                FC_UiDrawZero(&draw1);
                draw1.glyph = 9;
                draw1.x = 29 << 14;
                draw1.y = (228 + 48 * row) << 12;
                FC_UiDrawSpriteSubmit(&draw1, scr->res_handle);
            }
        }
        if (scr->list_ctrl->dirty_flag) {
            scratch_buf = FC_AllocAligned(4096, 32);
            if (scratch_buf) {
                FC_CPU_FILL_FAST_ZERO(scratch_buf, 4096);
                scr->list_ctrl->dirty_flag = 0;
                for (idx = 0; idx < 3; idx++)
                    FC_ShortcutRenderRow(scr, FC_ShortcutListGetVisible(scr->list_ctrl, idx), idx, scratch_buf);
                psz_delete_array(scratch_buf);
            }
        }
        break;
    }

    prev_hover = scr->hovered_btn;
    FC_PictoUiTickBase(scr);
    if (scr->sub_mode != 3 && prev_hover != scr->hovered_btn) {
        hint_id = -1;
        if (scr->hovered_btn >= 0) {
            if (scr->hovered_btn == 0)
                hint_id = 5;
            else if (scr->hovered_btn == 1)
                hint_id = 6;
            else if (scr->hovered_btn == 2)
                hint_id = scr->screen_mode == 3 ? 9 : 7;
        }
        FC_ShortcutSetHint(scr, hint_id);
    }

    switch (FC_AS_UINT(scr->screen_mode)) {
    case 0:
        for (idx = 0; idx < 3; idx++) {
            entry = FC_ShortcutPanelGetEntry(FC_PictoGetPanelState(), idx);
            if (entry) {
                FC_UiDrawZero(&draw2);
                draw2.glyph = FC_ShortcutIconGlyphs[entry[769]];
                draw2.x = 29 << 14;
                draw2.y = (228 + 48 * idx) << 12;
                FC_UiDrawSpriteSubmit(&draw2, scr->res_handle);
            }
        }
        if (FC_PictoGetPanelState()->dirty_flag) {
            scratch_buf = FC_AllocAligned(4096, 32);
            if (scratch_buf) {
                FC_CPU_FILL_FAST_ZERO(scratch_buf, 4096);
                FC_PictoGetPanelState()->dirty_flag = 0;
                for (idx = 0; idx < 3; idx++) {
                    entry = FC_ShortcutPanelGetEntry(FC_PictoGetPanelState(), idx);
                    if (entry)
                        FC_ShortcutRenderRow(scr, entry, idx, scratch_buf);
                    else {
                        u8 *vram_dst = FC_SUB_OBJ_VRAM_BASE;
                        vram_dst += (idx << 12) + 118784;
                        FC_CPU_FILL_FAST_ZERO(vram_dst, 4096);
                    }
                }
                psz_delete_array(scratch_buf);
            }
        }
        if (FC_PictoUiBackPressed(scr)) {
            FC_SfxPlay2D(0, 1, 0, 0, -1);
            FC_PictoUiCloseWithCode(scr, 0);
            return;
        }
        if (scr->clicked_flag) {
            FC_ShortcutHandleMode0Click(scr);
            FC_PictoClearClick(scr);
        }
        break;
    case 1:
        if (FC_PictoUiBackPressed(scr)) {
            FC_SfxPlay2D(0, 1, 0, 0, -1);
            panel = FC_PictoGlobalsUnk[1];
            if (panel)
                FC_PictoUiCloseWithCode(panel, 1);
            return;
        }
        break;
    case 3:
        FC_UiDrawZero(&draw3);
        draw3.glyph = 4;
        draw3.x = 5 << 12;
        draw3.y = 0x13a000;
        FC_UiDrawSpriteSubmit(&draw3, scr->res_handle);
        scr->quick_slots[0] = FC_ShortcutStoreGetA(FC_ShortcutStoreGet());
        scr->quick_slots[1] = FC_ShortcutStoreGetB(FC_ShortcutStoreGet());
        for (idx = 0; idx < 2; idx++) {
            slot_idx = scr->quick_slots[idx];
            if (slot_idx >= 0) {
                row = slot_idx - scr->list_ctrl->top_row;
                if (row >= 0 && row < 3) {
                    FC_UiDrawZero(&draw4);
                    draw4.glyph = 13;
                    draw4.x = 29 << 14;
                    draw4.y = (228 + 48 * row) << 12;
                    FC_UiDrawSpriteSubmit(&draw4, scr->res_handle);
                }
            }
        }
    case 2:
        if (FC_PictoUiBackPressed(scr)) {
            FC_SfxPlay2D(0, 1, 0, 0, -1);
            panel = FC_PictoGlobalsUnk[1];
            if (panel)
                FC_ShortcutCloseEdit(panel);
            return;
        }
        if (scr->clicked_flag) {
            switch (scr->hovered_btn) {
            case 1:
                scr->drag_state = 1;
                break;
            case 2:
                scr->drag_state = 2;
                FC_ShortcutStartDrag(scr, scr->drag_active_id - 7);
                break;
            case 0:
            default:
                scr->drag_state = 0;
                break;
            }
            FC_ShortcutCommitClick(scr);
            FC_PictoClearClick(scr);
        }
        break;
    }

    panel = FC_TouchOverlayMgrGet();
    if (panel)
        FC_TouchOverlayTick(panel);
}
