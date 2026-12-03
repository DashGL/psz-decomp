// FUN_020a59c8 - readable. matched: src/arm9/FUN_020a59c8.c
//
// Updates the PictoChat / Visual Chat canvas editor each frame: submits OAM
// canvas sprites, draws mode-specific overlay banners, handles back/close
// button actions, and routes touch strokes to draw, stamp, or erase handlers.

#include "psz_arm9_final_c.h"

static inline enum FcBoolEnum picto_has_flag4(u16 val)
{
    return FC_ENUM_BOOL(val & 4);
}

#ifdef __cplusplus
extern "C" {
#endif

void PictoChatUi_Update(FcPictoEditorUi *ui)
{
    int idx;
    FcUiDrawSprite spr_mode, spr_chat, spr_net;
    void *overlay_mgr;

    if (ui->overlay_active) {
        overlay_mgr = FC_TouchOverlayMgrGet();
        if (overlay_mgr)
            FC_TouchOverlayTick(overlay_mgr);
    }
    for (idx = 0; idx < ui->oam_count; idx++)
        FC_OamSubmitSingle(FC_SubOamMgrUnk, &ui->canvas_oam[idx], ui->affine_idx);
    FC_PictoUiTickBase(ui);
    if (ui->ui_mode == 1 || ui->ui_mode == 3) {
        FC_UiDrawSpriteSubmit(&ui->pen_spr, ui->res_handle);
        FC_UiDrawZero(&spr_mode);
        spr_mode.glyph = ui->ui_mode == 1 ? 14 : 15;
        spr_mode.x = 524288;
        spr_mode.y = 786432;
        FC_UiDrawSpriteSubmit(&spr_mode, ui->res_handle);
    } else if (!FC_ChatIsSuppressed()) {
        FC_UiDrawZero(&spr_chat);
        spr_chat.glyph = 12;
        spr_chat.x = 757760;
        spr_chat.y = 1478656;
        FC_UiDrawSpriteSubmit(&spr_chat, ui->res_handle);
    } else if (FC_NetChatBlocked() == 0) {
        FC_UiDrawZero(&spr_net);
        spr_net.glyph = 13;
        spr_net.x = 135168;
        spr_net.y = 1486848;
        FC_UiDrawSpriteSubmit(&spr_net, ui->res_handle);
    }
    if (!ui->closed_flag && ui->can_interact()) {
        ui->stroke_state = 0;
        if (FC_PictoUiBackPressed(ui) && ui->ui_mode != 2) {
            FC_SfxPlay2D(0, 1, 0, 0, -1);
            if (ui->ui_mode == 1)
                FC_PictoUiCloseWithCode(ui, 2);
            else if (ui->ui_mode == 3)
                FC_PictoUiCloseWithCode(ui, 6);
            else
                FC_PictoUiCloseDefault();
        } else if (picto_has_flag4(ui->pen_flags))
            FC_PictoUiHandleStroke(ui, FC_PictoStrokeDraw);
        else if (picto_has_flag4(ui->stamp_flags))
            FC_PictoUiHandleStroke(ui, FC_PictoStrokeStamp);
        else
            FC_PictoUiHandleStroke(ui, FC_PictoStrokeErase);
    }
}

#ifdef __cplusplus
}
#endif
