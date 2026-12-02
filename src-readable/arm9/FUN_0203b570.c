// FUN_0203b570 - readable. matched: src/arm9/FUN_0203b570.c
/* Reset a player actor's combat state, detaching aura FX, weapon FX, Mag equipment, model, and HUD. */
#include <psz_stage_v5.h>

void PlayerActor_ResetCombatStateV5(PlayerActorV5 *actor)
{
    void *hud_mgr;

    if (actor->move_mode == PLAYER_V5_MODE_SPECIAL_CLEAN)
        PlayerActor_ExitSpecialModeV5(actor);
    actor->done_cb = 0;
    actor->active_slot = STAGE_V5_HANDLE_NONE;
    if (actor->aura_fx) {
        EffectNode_ReleaseV5(actor->aura_fx);
        actor->aura_fx = 0;
    }
    PlayerActor_ClearTargetsV5(actor);
    WeaponFxMgr_ClearOwnerV5(WeaponFxMgr_GetInstanceV5(), actor->net_actor_id);
    MagMgr_DetachEquipV5(MagMgr_GetInstanceV5(), actor->equip_set);
    actor->equip_set = 0;
    PlayerActor_SetComboModeV5(actor, 0);
    PLAYER_V5_FLAGS_VOL(actor) &= ~PLAYER_V5_FLAG_BIT3;
    PLAYER_V5_FLAGS_VOL(actor) |= PLAYER_V5_FLAG_BIT1;
    PLAYER_V5_FLAGS_VOL(actor) |= PLAYER_V5_FLAG_BIT0;
    PLAYER_V5_FLAGS_VOL(actor) &= ~PLAYER_V5_FLAG_BIT30;
    PlayerActor_DetachModelV5(actor);
    hud_mgr = g_PlayerHudMgrV5;
    if (hud_mgr)
        PlayerHudMgr_ClearSlotV5(hud_mgr, actor->party_slot);
}
