// FUN_02038464 - readable. matched: src/arm9/FUN_02038464.c
/* Look up a character's model scale factor from the NPC or playable-class scale table. */
#include <psz_stage_v4.h>

u32 PlayerAppearance_GetModelScale(PlayerAppearanceV4 *app)
{
    if (PlayerAppearance_IsNPCV4(app) == 1) {
        s32 npc_idx = app->model_class_id - PLAYER_NPC_APPEARANCE_BASE;
        if (npc_idx >= 0 && npc_idx < PLAYER_NPC_APPEARANCE_COUNT)
            return g_PlayerNpcScaleTableV4[npc_idx];
    } else {
        u32 class_idx = app->model_class_id;
        if (class_idx < PLAYER_PC_APPEARANCE_COUNT)
            return g_PlayerPcScaleTableV4[class_idx];
    }
    return FX32_ONE;
}
