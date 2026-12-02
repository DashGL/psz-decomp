// FUN_020969a8 - readable. matched: src/arm9/FUN_020969a8.c
/* Dispatch a field-chat trigger code [0..6] to the NPC chat box in non-city areas. */
#include <psz_world_fx.h>

s32 FieldChatMgr_TriggerEvent(FieldChatMgr *mgr, s32 trigger_idx)
{
    WorldAreaKey area_key;

    if (trigger_idx >= 0 && trigger_idx < FIELD_CHAT_TRIGGER_COUNT && mgr->chat_box) {
        WorldAreaKey *key_ptr;

        AreaManager_GetCurrentKey(&area_key, g_WorldAreaMgr);
        key_ptr = &area_key;
        if (AreaKey_IsValid(key_ptr) && !AreaKey_GetCityVariant(key_ptr, 0)) {
            NpcChatBox_PostMessage(mgr->chat_box, FieldChat_GetTriggerCode(trigger_idx));
            return 1;
        }
    }
    return 0;
}
