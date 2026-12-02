// FUN_0203c1bc - readable. matched: src/arm9/FUN_0203c1bc.c
/* Allocate and construct the singleton local player actor from saved appearance and equipment data. */
#include <psz_stage_v5.h>

PlayerActorV5 *PlayerActor_CreateLocalV5(u32 spawn_arg, u32 slot_arg)
{
    PlayerInitDataV5 app_data;
    PlayerInitDataV5 equip_data;
    u8 visual_key[16];

    app_data = *SaveData_GetCharAppearanceV5(ResMgr_GetInstanceV5());
    {
        PlayerItemKeyV5 item_key;
        s32 idx;
        s32 sum = 0;
        s32 should_zero;

        for (idx = 0; idx < 3; idx++)
            sum += app_data.vals[idx];
        item_key = app_data.key;
        should_zero = PLAYER_V5_KEY_IS_ZERO_EMPTY(item_key, sum);
        if (PLAYER_V5_NZ_BOOL(should_zero)) {
            app_data.key.bytes[0] = 0;
            app_data.key.bytes[1] = 0;
        }
    }
    equip_data = *SaveData_GetCharEquipV5(ResMgr_GetInstanceV5());
    if (!g_StageLocalPlayerV5) {
        PlayerActorV5 *player = Heap_AllocZeroV5(PLAYER_V5_ALLOC_SIZE);
        if (player)
            player = PlayerActor_CtorFullV5(player, spawn_arg, slot_arg, &app_data, &equip_data);
        g_StageLocalPlayerV5 = player;
        if (player && player->equip_set) {
            PlayerEquip_BuildVisualKeyV5(visual_key, player->equip_set->weapon_key);
            PartyMgr_SyncWeaponVisualV5(PLAYER_V5_LOCAL_PLAYER()->net_actor_id, visual_key);
        }
    }
    return g_StageLocalPlayerV5;
}
