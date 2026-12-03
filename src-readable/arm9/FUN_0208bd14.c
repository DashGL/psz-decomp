// FUN_0208bd14 - readable. matched: src/arm9/FUN_0208bd14.c
/* Render the field HUD overlay: action palette, status bars, party list, radar, and host badge. */
#include <psz_ui_v7.h>

void FieldHud_RenderOverlay(FieldHudOverlay *hud)
{
    LocalPlayerStatus *local_player;

    HudDraw_BeginPass();
    ActionPalette_DrawAnchor(ActionPalette_GetMgr(), hud->hud_anchor);
    FieldHud_DrawStatusBars(hud);
    FieldHud_DrawPartyList(hud);
    FieldHud_DrawBuffIcons(hud);
    RadarMgr_UpdateLayout(FieldHud_GetRadarMgr(), 1, hud->minimap_ctx);
    RadarMgr_Draw(FieldHud_GetRadarMgr(), 1, hud->radar_obj);
    local_player = g_LocalPlayerStatus;
    if (local_player) {
        s32 local_id;
        if (PartyNet_IsHost(&g_PartyNetSession) ||
            (local_id = local_player->actor_id, local_id == PartyNet_GetHostActorId(&g_PartyNetSession)))
            UiSprite_DrawIconAt(HUD_PARTY_BADGE_ICON, HUD_PARTY_BADGE_X, HUD_PARTY_BADGE_Y,
                                CommonUi_GetPrimaryHandle(CommonUi_GetInstance()));
    }
    FieldHud_DrawPrompts(hud);
    HudDraw_EndPass();
}
