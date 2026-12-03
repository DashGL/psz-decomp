// FUN_020ac904 - readable. matched: src/arm9/FUN_020ac904.c
/* Trigger a valid player shortcut index (< 80) on the save manager and notify the actor via vtable slot 65. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void PlayerActor_TriggerShortcut(PlayerShortcutActor *actor, u32 shortcut_idx)
{
    if (!NpcActor_IsDisabled(actor) && shortcut_idx < PLAYER_SHORTCUT_MAX) {
        SaveData_TriggerShortcut(SaveData_GetMgr(), shortcut_idx);
        actor->on_shortcut_triggered();
    }
}

#ifdef __cplusplus
}
#endif
