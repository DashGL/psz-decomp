// FUN_020a60f8 - readable. matched: src/arm9/FUN_020a60f8.c
//
// Constructs the Visual Chat shortcut-list screen, loading sub-screen assets,
// initializing six 2x3 OAM preview tiles and a description text box, and
// registering mode-specific buttons and pending edited card commits.

#include "psz_arm9_final_c.h"

void *ShortcutUi_Create(FcShortcutScreen *scr, void *parent, int mode)
{
    int row, col, tile_idx, idx;
    void *obj, *source;
    FcShortcutPanelState *panel;

    FC_PictoBaseCtor(scr, parent);
    scr->vtable = FC_ShortcutVtblMain;
    scr->sub_vtable = FC_ShortcutVtblSub;
    scr->screen_mode = mode;
    scr->sheet_handle = -1;
    scr->list_ctrl = 0;
    scr->state_304 = 0;
    scr->state_308 = 0;
    scr->edit_enabled = 1;
    scr->sub_mode = 0;
    scr->text_box = 0;
    scr->msg_handle = -1;
    scr->drag_state = 0;
    FC_UiDrawZero(&scr->cursor_spr);
    FC_MemZero(scr->quick_slots, 8);
    FC_PictoGlobalsDat->active_screen = scr;
    for (idx = 0; idx < 2; ++idx)
        scr->quick_slots[idx] = -1;
    if (scr->screen_mode == 2 && FC_ShortcutStoreCount(FC_ShortcutStoreGet()) > 0)
        scr->screen_mode = 3;
    FC_PictoSetupLayout(&scr->sub_vtable, FC_ShortcutLayoutSpec, 7, 3, 5);
    scr->res_handle = FC_GfxLoadSubAsset(FC_GfxMgrGet(), FC_ShortcutAssetA, FC_ShortcutAssetB, 2);
    for (row = 0; row < 3; ++row)
        for (col = 0; col < 2; ++col) {
            tile_idx = row * 2 + col;
            FC_OamInitAttr(&scr->oam_slots[tile_idx], 108 + col * 64, 36 + row * 48, 0,
                           0, 0, 0, 0xc0000000U, 0, (29 * 4096 + (tile_idx * 4096) / 2) / 128, 0, 0);
        }
    obj = psz_new(60);
    if (obj)
        obj = FC_TextBoxCtor(obj);
    scr->text_box = obj;
    if (scr->text_box) {
        FcUiTextDesc8 text_desc;
        FC_TextBoxSetMode(scr->text_box, 1);
        text_desc = FC_ShortcutTextDesc;
        FC_TextBoxInitDesc(scr->text_box, &text_desc);
        FC_UiTextBoxClear(scr->text_box, 0);
        obj = FC_MsgMgrGetInstance();
        if (obj)
            scr->msg_handle = FC_MsgMgrLoadFile(obj, FC_ShortcutMsgPath, 12);
    }
    switch (FC_AS_UINT(scr->screen_mode)) {
    case 0:
        FC_PictoRegisterBtns(scr, FC_ShortcutBtns0, 10);
        idx = FC_PictoGlobalsDat->slot_mode0;
        panel = FC_PictoGetPanelState();
        panel->scroll_row = idx;
        panel->dirty_flag = 1;
        break;
    case 1:
        FC_ShortcutListInit(scr);
        FC_PictoRegisterBtns(scr, FC_ShortcutBtns1, 10);
        FC_ShortcutSetHint(scr, 1);
        break;
    case 2:
    case 3:
        scr->edit_enabled = FC_SessionGetMode(FC_FieldSessionState) != 1;
        FC_ShortcutListInit(scr);
        if (!scr->edit_enabled)
            FC_PictoRegisterBtns(scr, FC_ShortcutBtns2, 10);
        else {
            if (scr->screen_mode == 3)
                FC_ShortcutBtnEditRow[20] = 5;
            else
                FC_ShortcutBtnEditRow[20] = 2;
            FC_PictoRegisterBtns(scr, FC_ShortcutBtnsEdit, 10);
            if (FC_PictoPendingSlotDat[0] >= 0 && scr->list_ctrl) {
                if (FC_PictoHasEditDirty()) {
                    source = FC_PictoGetEditBuf(scr);
                    idx = FC_PictoPendingSlotDat[1];
                    if (idx >= 0) {
                        FC_PictoSaveCardData(FC_ShortcutListGetSlot(scr->list_ctrl, idx), source);
                        FC_ShortcutShowNotice(scr, FC_ShortcutSaveStr);
                    }
                    FC_PictoClearEditBuf(scr);
                }
                FC_ShortcutListScrollTo(scr->list_ctrl, FC_PictoPendingSlotDat[0]);
            }
        }
        if (FC_PictoPendingSlotDat[0] < 0 && scr->list_ctrl) {
            if (scr->screen_mode == 2)
                FC_ShortcutListScrollTo(scr->list_ctrl, FC_PictoGlobalsDat->slot_mode2);
            else if (scr->screen_mode == 3)
                FC_ShortcutListScrollTo(scr->list_ctrl, FC_PictoGlobalsDat->slot_mode3);
        }
        break;
    }
    FC_PictoPendingSlotDat[1] = -1;
    FC_PictoPendingSlotDat[0] = -1;
    scr->active_tab = scr->edit_enabled;
    FC_TouchOverlayReset();
    FC_UiDrawSpriteSubmit(&scr->cursor_spr, scr->sheet_handle);
    FC_PictoRefreshVisuals(scr);
    return scr;
}
