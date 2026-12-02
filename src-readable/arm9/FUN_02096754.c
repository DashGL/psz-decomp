// FUN_02096754 - readable. matched: src/arm9/FUN_02096754.c
/* Update the NPC chat box when active in a non-city singleplayer field area. */
#include <psz_world_fx.h>

void FieldChatMgr_UpdateField(FieldChatMgr *mgr)
{
    WorldAreaKey area_key;

    if (GameConfig_IsSingleplayer(g_GameConfig) && mgr->active_flag && mgr->chat_box) {
        WorldAreaKey *key_ptr;

        AreaManager_GetCurrentKey(&area_key, g_WorldAreaMgr);
        key_ptr = &area_key;
        if (AreaKey_IsValid(key_ptr) && !AreaKey_GetCityVariant(key_ptr, 0))
            NpcChatBox_Update(mgr->chat_box);
    }
}
