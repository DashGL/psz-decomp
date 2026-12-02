// FUN_02096424 - readable. matched: src/arm9/FUN_02096424.c
/* Look up the field-chat trigger code for a validated trigger index [0..6]. */
#include <psz_world_fx.h>

u32 FieldChat_GetTriggerCode(s32 trigger_idx)
{
    if (trigger_idx >= 0 && trigger_idx < FIELD_CHAT_TRIGGER_COUNT)
        return g_FieldChatTriggerTable[trigger_idx];
    return 0;
}
