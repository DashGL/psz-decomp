// FUN_02094db8 - readable. matched: src/arm9/FUN_02094db8.c
/* Recreate an NPC actor's proximity sensor and register its collision trigger sphere. */
#include <psz_ui_v7.h>

void NpcActor_InitProximityTrigger(NpcActorState *npc)
{
    UiV7PairFx center_xz;
    UiV7PairFx reg_info;
    VecFx32 reg_params;

    if (npc->sensor_obj) {
        SensorObj_Destroy(npc->sensor_obj);
        npc->sensor_obj = 0;
    }
    npc->sensor_obj = SensorObj_Create(&npc->position, NPC_SENSOR_RADIUS, npc->yaw, NPC_SENSOR_RADIUS, 1, 0);
    NpcTriggerSphere_Init(&npc->sphere_kind);
    center_xz.x = npc->position.x;
    center_xz.y = npc->position.z;
    CollisionSphere_Set(&npc->sphere_kind, &center_xz, NPC_TRIGGER_RADIUS);
    npc->trigger_flags |= 1;
    npc->trigger_header = 0;
    CollisionVolume_SetKind(&npc->trigger_header, 1);
    npc->trigger_copy_kind = npc->sphere_kind;
    npc->trigger_copy_data = npc->sphere_data;
    npc->trigger_radius = NPC_TRIGGER_RADIUS;
    reg_params = g_NpcTriggerParams;
    reg_info = UIV7_LOAD_PAIR(g_NpcTriggerInfoTable, 6);
    reg_info.y = npc->actor_id;
    npc->trigger_handle = CollisionMgr_Register(CollisionMgr_GetInstance(), &npc->trigger_header, 1, &reg_params, &reg_info);
    CollisionMgr_SetActive(CollisionMgr_GetInstance(), npc->trigger_handle, 0);
}
