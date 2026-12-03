// FUN_0203dbcc - readable. matched: src/arm9/FUN_0203dbcc.c
/* Finalize local player spawn setup: bind appearance, weapons, status icon, drop shadow, and lobby/dead camera. */
#include "psz_arm9_final_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void LocalPlayer_OnSpawnReady(char *player)
{
    u32 icon_desc[25], shadow_desc[25];
    FbVec3Union shadow_pos, shadow_scale;
    char *shadow_fx, *mgr;

    FbPlayerBase_SyncAppearance(player);
    FbPlayer_ApplyParts(player);
    FbInputCtrl_BindPos(FB_ADD_BYTES(player, 588), FB_HUD_I32(player, 252), FB_ADD_BYTES(player, 156), FB_HUD_U16(player, 192), 4);
    FbInputCtrl_SendEvent(FB_ADD_BYTES(player, 588), FB_HUD_I32(player, 252), 0, 0, 17);
    FbPlayer_InitCombatState(player);
    FbPlayer_InitActionBar(player);
    FbPlayer_InitTechLinks(player);
    FbPlayer_ResetIdle(player);
    FbPlayer_EquipShield(player, FB_ADD_BYTES(player, 416), 0);
    FbPlayer_EquipWeapon(player, FB_ADD_BYTES(player, 384));
    FB_LP_U32(player, 264) = FbPlayer_IsInLobby(player) ? 1024 : 696;
    FB_HUD_I32(player, 576) = 24;
    FB_HUD_I32(player, 204) = -1;
    FB_HUD_I32(player, 612) = 0;
    FbPlayer_ApplyVisualScale(player, FB_LP_U32(player, 212), 4);

    FbFxDesc_Init(icon_desc);
    icon_desc[22] = FB_LP_U32(player, 252);
    icon_desc[21] = 54;
    FB_LP_PTR(player, 660) = FbStatusIcon_Create(icon_desc);
    if (FB_LP_PTR(player, 660))
        FbStatusIcon_SetVisible(FB_LP_PTR(player, 660), 0);
    ((FbHudPlayer *)player)->OnChatOpenStop();

    if (g_FbShadowMgrPtr) {
        FbFxDesc_Init(shadow_desc);
        FB_SET_POS_VEC(&shadow_pos, FB_LP_U32(player, 156), FB_LP_U32(player, 160) + 205, FB_LP_U32(player, 164));
        FB_FX_VEC3_AT(shadow_desc, 8) = shadow_pos;
        shadow_scale.x = 3686;
        shadow_scale.y = 4096;
        shadow_scale.z = 3686;
        FB_FX_VEC3_AT(shadow_desc, 11) = shadow_scale;
        shadow_desc[21] = 5;
        shadow_desc[22] = FB_LP_U32(player, 252);
        FB_LP_PTR(player, 224) = FbEffect_Spawn(shadow_desc, 0, 0);
        shadow_fx = FB_CHAR_PTR(FB_LP_PTR(player, 224));
        if (shadow_fx)
            FB_LP_U32(shadow_fx, 228) &= ~1u;
    }

    if (FbPlayer_IsInLobby(player)) {
        mgr = FB_CHAR_PTR(g_FbPlayerMgrPtr);
        if (mgr)
            FbCamMgr_SetPreset(mgr, 0, 0);
        mgr = FB_CHAR_PTR(FbBgmMgr_Get());
        if (FB_HUD_I32(mgr, 8) == 7)
            FbBgmMgr_SwitchTrack(FbBgmMgr_Get(), 0, 1);
        FB_VOL_FLAGS_AT(player, 248) &= ~4u;
        ((FbHudPlayer *)player)->v23();
        FbPlayer_SyncLobbyEquip(player);
        FbPlayer_InitLobbyPos(player);
    } else if (!FB_HUD_U16(player, 334)) {
        FB_VOL_FLAGS_AT(player, 248) |= 0x40000000u;
        mgr = FB_CHAR_PTR(g_FbPlayerMgrPtr);
        if (mgr)
            FbCamMgr_SetDeadCam(mgr, 0, g_FbDeadCamParam, 0);
    }

    FB_HUD_S8(player, 511) = -1;
    FB_LP_U32(player, 592) &= ~4u;
    FB_VOL_FLAGS_AT(player, 248) &= ~2u;
    FB_LP_U32(player, 3616) = 0;
}

#ifdef __cplusplus
}
#endif
