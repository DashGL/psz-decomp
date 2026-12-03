// FUN_0203d55c - readable. matched: src/arm9/FUN_0203d55c.c
/* Push local player vitals to HUD/radar, toggle action prompt visibility, and handle chat open/close transitions. */
#define FB_SELF_0203D55C
#define FB_USE_ALWAYS_INLINE
#include "psz_arm9_final_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void LocalPlayer_UpdateHudAndChat(FbHudPlayer *player)
{
    FbHudStatusPacket hud_status;
    int slot_idx, hide_prompt;
    char *panel_or_target;

    hud_status.portrait_kind = 1;
    hud_status.charge_percent = 0;
    hud_status.status_icon = -1;
    hud_status.max_hp = 0;
    hud_status.cur_hp = 0;
    hud_status.max_pp = 0;
    hud_status.cur_pp = 0;
    hud_status.slot_index = 0;
    FbMem_ZeroBytes(hud_status.buff_levels, 8);
    for (int idx = 0; idx < 2; idx++)
        hud_status.buff_levels[idx] = 0;

    slot_idx = FB_HUD_I32(player, 0xfc);
    slot_idx = FB_HUD_VOL_SLOT(slot_idx);
    if (slot_idx >= 0 && slot_idx < 4) {
        hud_status.portrait_kind = FB_HUD_U8(player, 0x7a);
        hud_status.cur_hp = FB_HUD_U16(player, 0x14e);
        hud_status.max_hp = FB_HUD_U16(player, 0x5c);
        hud_status.cur_pp = FB_HUD_U16(player, 0x150);
        hud_status.max_pp = FB_HUD_U16(player, 0x5e);
        hud_status.slot_index = slot_idx;
        hud_status.charge_percent = FB_HUD_S16(player, 0x154) / 100;
        hud_status.status_icon = FbBuffMgr_GetPrimaryStatus(FB_ADD_BYTES(player, 0x158));
        for (int idx = 0; idx < 2; idx++)
            hud_status.buff_levels[idx] = fb_hud_has_flag(player, 0x8000u) ? 1 : FbBuffMgr_GetLevel(FB_ADD_BYTES(player, 0x158), idx);
        FbHudMgr_UpdatePlayerStatus(FbHudMgr_Get(), &hud_status);
        if (FbGameMode_GetState()->is_multiplayer == 1)
            FbRadarMgr_SetPlayerMarker(FbRadarMgr_Get(), FB_HUD_I32(player, 0xb4), FB_HUD_I32(player, 0xbc), FB_HUD_U16(player, 0xc0), slot_idx);
    }

    panel_or_target = FbUiMgr_GetPanel(player, 3);
    hide_prompt = 0;
    if ((panel_or_target && FB_HUD_U8(panel_or_target, 0x110)) || FbWeaponMgr_IsBusy(FbWeaponMgr_Get()) || FbCutscene_IsPlaying()) {
        if (FB_HUD_I32(player, 0x280) != 3 && FB_HUD_I32(player, 0x280) != 4 && FB_HUD_I32(player, 0x240) != 9 && FB_HUD_I32(player, 0x240) != 10) {
            if (FB_HUD_S16(player, 0xd8c)) {
                if (!FB_HUD_S8(player, 0xd8f))
                    hide_prompt = 1;
                else if (!FbEntity_IsValidAttacker(FB_HUD_I32(player, 0xbf0))) {
                    panel_or_target = FbTargetMgr_Lookup(FB_HUD_I32(player, 0xbf0));
                    if (panel_or_target) {
                        if (FB_HUD_I32(panel_or_target, 0xc))
                            hide_prompt = 1;
                        else if (FbWeaponMgr_IsBusy(FbWeaponMgr_Get()))
                            hide_prompt = 1;
                    } else
                        hide_prompt = 1;
                }
            } else
                hide_prompt = 1;
        }
    }

    if (hide_prompt)
        FbHudMgr_HideActionPrompt(FbHudMgr_Get());
    else
        FbHudMgr_ShowActionPrompt(FbHudMgr_Get());

    if (FB_HUD_I32(player, 0xe28) == 1 && !FbChat_IsOpen()) {
        FbInputCtrl_SendEvent(FB_ADD_BYTES(player, 0x24c), FB_HUD_I32(player, 0xfc), 0, 0, 11);
        FB_HUD_I32(player, 0xf8) &= ~1;
        FB_HUD_I32(player, 0xe28) = 0;
        FB_HUD_U16(player, 0x256) = 0;
    } else if (!FB_HUD_I32(player, 0xe28) && FbChat_IsOpen() == 1) {
        FbInputCtrl_SendEvent(FB_ADD_BYTES(player, 0x24c), FB_HUD_I32(player, 0xfc), 0, 0, 10);
        FB_HUD_I32(player, 0xf8) |= 1;
        FB_HUD_I32(player, 0xe28) = 1;
        player->OnChatOpenStop();
        player->OnChatOpenReset();
    }
}

#ifdef __cplusplus
}
#endif
