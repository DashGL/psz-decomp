// FUN_020a54fc - readable. matched: src/arm9/FUN_020a54fc.c
//
// Constructs the PictoChat / Visual Chat drawing UI controller, loading mode-
// specific layouts, palettes, button tables, 4 KB canvas buffer, affine OAM
// matrix, canvas preview sprites, and initial brush/tab state.

#include "psz_game_v10.h"

void *PictoChatUi_Create(G10PictoChatUi *ui, u32 mode, void *parent)
{
    int idx, affine_mtx[4];
    u8 *card_src;

    G10_PictoBaseCtor(ui, parent);
    ui->vtable = G10_PictoVtableMain;
    ui->sub_vtable = G10_PictoVtableSub;
    G10_PictoDrawCtxInit(ui->draw_ctx);
    ui->cursor_x = 8;
    ui->cursor_y = 37;
    ui->state_1904 = 0;
    ui->state_1908 = 0;
    ui->canvas_buf = 0;
    G10_PictoStampCtrlInit(ui->stamp_ctrl);
    ui->ui_mode = mode;
    G10_ICON_ZERO(&ui->pen_icon_id);
    ui->dirty_flag = 0;
    ui->closed_flag = 0;
    G10_PictoGlobal->instance = ui;
    G10_PictoSetupLayout(&ui->sub_vtable, ui->ui_mode != 2 ? G10_PictoLayoutMain : G10_PictoLayoutAlt, 7, 3, 5);
    G10_PictoApplyPalette(G10_PictoPaletteSpec, &G10_PictoPaletteRows[ui->ui_mode == 2 ? 1 : 0]);
    if (ui->ui_mode == 2)
        ui->res_handle = G10_GfxLoadSubAsset(G10_GfxMgrGetInstance(), G10_PictoAssetAltA, G10_PictoAssetAltB, 2);
    else
        ui->res_handle = G10_GfxLoadSubAsset(G10_GfxMgrGetInstance(), G10_PictoAssetMainA, G10_PictoAssetMainB, 2);
    ui->canvas_buf = G10_WifiAllocRecvBuf(G10_PICTO_CANVAS_BUF_SIZE);
    G10_CPU_FILL_FAST(0, ui->canvas_buf, G10_PICTO_CANVAS_BUF_SIZE);
    switch (ui->ui_mode) {
    case 1:
    case 3:
        G10_PictoRegisterButtons(ui, G10_PictoBtnTableEdit, 10);
        card_src = G10_PictoGetCardSlot(ui);
        if (card_src) {
            G10_PictoLoadCardData(card_src, ui->card_buf);
            G10_PictoGlobal->active_slot = card_src[768];
            G10_PictoSyncPreview(ui);
        }
        ui->pen_icon_id = 10;
        {
            u32 *def_pos = G10_PICTO_DEF_POS_PTR;

            ui->pen_pos_x = def_pos[1];
            ui->pen_pos_y = def_pos[2];
        }
        G10_PictoResetBrush();
        ui->dirty_flag = 1;
        break;
    case 0:
        G10_PictoRegisterButtons(ui, G10_PictoBtnTableView, 10);
        card_src = G10_PictoGlobal->pending_card;
        if (card_src) {
            G10_PictoLoadCardData(card_src, ui->card_buf);
            G10_PictoGlobal->active_slot = G10_PictoGlobal->pending_card[768];
        }
        G10_PictoResetBrush();
        ui->dirty_flag = 1;
        break;
    case 2:
        G10_PictoRegisterButtons(ui, G10_PictoBtnTableView, 10);
        G10_PictoClearCanvas(ui->draw_ctx);
        G10_PictoDisableBtn(ui, 0);
        G10_PictoDisableBtn(ui, 9);
        break;
    }
    affine_mtx[0] = 2048;
    affine_mtx[1] = 0;
    affine_mtx[2] = 0;
    affine_mtx[3] = 2048;
    ui->affine_handle = G10_OamRegisterAffine(G10_SubScreenOamMgr, affine_mtx);
    for (idx = 0; idx < 2; idx++)
        G10_PictoInitCanvasSprite(ui->sprite_slots[idx], idx * 128, 37, 0, 0, 0, 768, 0xc0000000, 0, (126976 + (idx * 4096) / 2) / 128, 0, 0);
    ui->sprite_count = 2;
    switch (G10_PICTO_REGION_MODE) {
    case 1:
        G10_PictoSetPenMode(ui, 3);
        break;
    case 2:
        G10_PictoSetPenMode(ui, 4);
        break;
    default:
        G10_PictoSetPenMode(ui, 2);
        break;
    }
    G10_PictoSelectTab(ui, G10_PictoGlobal->active_slot);
    G10_PictoStampLoad(ui->stamp_ctrl);
    G10_PictoRefreshAll(ui);
    G10_PictoGlobal->clear_flag = 0;
    return ui;
}
