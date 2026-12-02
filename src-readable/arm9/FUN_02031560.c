// FUN_02031560 - readable. matched: src/arm9/FUN_02031560.c
/* Handle stage mode transitions by resetting map, event, player, and dynamic effect state. */
#include <psz_stage_v5.h>

void StageMode_OnTransitionV5(void *ctrl_ctx, s32 *mode_ptr)
{
    u32 in_field;

    if (*mode_ptr == STAGE_MODE_FIELD_MAX)
        StageMapMgr_ResetAllV5(StageMapMgr_GetInstanceV5());

    STAGE_V5_CHECK_FIELD_MODE(*mode_ptr, in_field);
    if (in_field == 1)
        StageEventMgr_ResetV5(g_StageEventMgrV5);

    in_field = (*mode_ptr == STAGE_MODE_LOBBY);
    if (in_field == 1) {
        void *player = PlayerMgr_GetActiveV5();
        if (player)
            PlayerActor_ResetOnLobbyV5(player);
    }

    EffectBank_ClearDynamicV5();
    STAGE_V5_CHECK_FIELD_MODE(*mode_ptr, in_field);
    if (in_field)
        EffectBank_ResetStageV5();
}
