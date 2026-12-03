// FUN_020a91f0 - readable. matched: src/arm9/FUN_020a91f0.c
/* Test whether the field quick-menu can open based on stage mode, local player state, and idle counter. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 FieldMenu_CanOpenQuickMenu(void *menu_ctx)
{
    s32 stage_name[5];
    s32 allowed = 0;

    RoomState_GetStageName(stage_name, g_RoomStateD);
    if (!StageName_QueryMode(stage_name, UIV7_AS_PTR(s32, allowed))) {
        QuickMenuPlayerObj *ply = g_QuickMenuPlayerD;
        if (ply) {
            if (ply->is_ready_for_menu() || NpcActor_IsDisabled(ply)) {
                if (FieldMenu_GetIdleCounter(menu_ctx) >= QUICK_MENU_MIN_COUNTER)
                    allowed = 1;
            }
        }
    }
    return allowed;
}

#ifdef __cplusplus
}
#endif
