// FUN_0203c8f0 - readable. matched: src/arm9/FUN_0203c8f0.c
/* Run one main per-frame player update: snapshot photon slots, step 11 subsystems, update timers, sync armor, and draw debug gauge. */
#include "psz_game_v9.h"

void Player_UpdateFrameAll(G9MainTickPlayer *actor)
{
    u32 cur_state;
    if (actor->tick_flags & G9_PLAYER_PAUSE_BIT)
        return;
    actor->photon_slots[0] = G9PhotonMgr_GetSlotVal(G9_AS_VOID_PTR(G9PhotonMgr_GetInstance()), 0);
    actor->photon_slots[1] = G9PhotonMgr_GetSlotVal(G9_AS_VOID_PTR(G9PhotonMgr_GetInstance()), 1);
    actor->photon_slots[2] = G9PhotonMgr_GetSlotVal(G9_AS_VOID_PTR(G9PhotonMgr_GetInstance()), 2);
    actor->photon_clear = 0;
    G9Player_TickSub01(actor);
    G9Player_TickSub02(actor);
    G9Player_TickSub03(actor);
    G9Player_TickSub04(actor);
    G9Player_TickSub05(actor);
    G9Player_TickSub06(actor);
    G9Player_TickSub07(actor);
    G9Player_TickSub08(actor);
    G9Player_TickSub09(actor);
    G9Player_TickSub10(actor);
    G9Player_TickSub11(actor);
    G9PhotonMgr_SetSlotVal(G9_AS_VOID_PTR(G9PhotonMgr_GetInstance()), actor->photon_slots[0], 0);
    G9PhotonMgr_SetSlotVal(G9_AS_VOID_PTR(G9PhotonMgr_GetInstance()), actor->photon_slots[1], 1);
    G9PhotonMgr_SetSlotVal(G9_AS_VOID_PTR(G9PhotonMgr_GetInstance()), actor->photon_slots[2], 2);
    actor->timer_a++;
    actor->timer_b++;
    actor->frame_counter++;
    cur_state = actor->action_state;
    if (G9_ENUM_BOOL(cur_state == 3 || cur_state == 0 || cur_state - 5 <= 2)) {
        actor->idle_counter++;
        G9Player_SetMoveState(actor, 0);
    } else {
        actor->idle_counter = 0;
        G9Player_SetMoveState(actor, 1);
    }
    if (actor->move_pulse) {
        actor->move_pulse = 0;
        actor->move_streak++;
    } else
        actor->move_streak = 0;
    G9WeaponRec_Copy(actor->saved_armor_rec, G9SaveMgr_GetEquippedArmorB(G9SaveMgr_GetInstance()));
    actor->armor_model_kind = G9_AS_S8(G9ArmorRec_GetModelKind(actor->saved_armor_rec));
    G9Player_SyncRenderAux(actor);
    if (G9Pad_IsHeld(G9_PAD_DEBUG_HOLD) && G9Pad_IsTriggered(G9_PAD_DEBUG_TRIG)) {
        if (actor->debug_gauge_on)
            actor->debug_gauge_on = 0;
        else
            actor->debug_gauge_on = 1;
    }
    if (actor->debug_gauge_on)
        G9DebugFont_PrintInt(5, 7, g_G9DebugGaugeFmt, actor->photon_gauge);
}
