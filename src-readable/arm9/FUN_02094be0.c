// FUN_02094be0 - readable. matched: src/arm9/FUN_02094be0.c
/* Spawn or warp an NPC ally into formation near the party leader and initialize combat, sensor, and entry FX. */
#include <psz_ui_v7.h>

void NpcActor_SpawnOrWarp(NpcActorState *npc)
{
    if (FieldScene_IsCutsceneActive()) {
        npc->action_state = NPC_STATE_CUTSCENE;
        NpcActor_EnterCutscene(npc);
        npc->state_flags |= NPC_FLAG_LOCKED_B;
        npc->state_flags |= NPC_FLAG_LOCKED_A;
    } else {
        NpcActorState *leader;

        NpcActor_ResetPhysics(npc);
        NpcActor_ResetCombatState(npc);
        leader = UIV7_AS_PTR(NpcActorState, FieldActor_FindById(Party_GetLeaderActorId()));
        if (leader) {
            VecFx32 slot_pos;
            VecFx32 leader_pos;
            u16 leader_yaw = leader->yaw;

            UiV7_Vec3Copy(&leader_pos, &leader->position);
            NpcFormation_ComputeSlotPos(NpcFormation_GetMgr(), &slot_pos, npc->actor_id, &leader_pos, leader_yaw);
            NpcActor_SetPosition(npc, &slot_pos);
            NpcActor_SetYaw(npc, leader->yaw);
        }
        NpcActor_ResetTimers(npc);
        NpcActor_InitEquip(npc, npc->equip_ctx, 0);
        npc->action_state = NPC_STATE_FIELD_IDLE;
        NpcActor_InitMove(npc, npc->move_ctx);
        if (npc->ready_flag < 0)
            npc->ready_flag = 0;
        npc->state_flags |= NPC_FLAG_ACTION_READY;
        npc->invuln_timer = NPC_SPAWN_INVULN_FRAMES;
        npc->anim_slot = NPC_ACTION_NONE;
        NpcActor_ApplyWeaponModel(npc, npc->weapon_id, 4);
        npc->state_flags &= ~NPC_FLAG_LOCKED_B;
        npc->state_flags &= ~NPC_FLAG_LOCKED_A;
        NpcActor_InitProximityTrigger(npc);
        NpcActor_ResetAiLinks(npc);
        if (g_NpcSpawnFxEnabled) {
            NpcSpawnEffectDesc fx_desc;
            VecFx32 fx_pos;

            SpawnFxDesc_Init(&fx_desc);
            UiV7_Vec3Set(&fx_pos, npc->position.x, npc->position.y + NPC_SPAWN_FX_Y_OFFSET, npc->position.z);
            fx_desc.position = fx_pos;
            fx_desc.fx_kind = NPC_SPAWN_FX_KIND;
            fx_desc.owner_id = npc->actor_id;
            UIV7_VOLATILE_PTR(NpcSpawnFxHandle, npc->spawn_fx) = SpawnFx_Create(&fx_desc, 0, 0);
            if (npc->spawn_fx)
                npc->spawn_fx->flags &= ~1;
        }
    }
    npc->pending_slot = NPC_ACTION_NONE;
    npc->state_flags |= NPC_FLAG_SPAWNED;
}
