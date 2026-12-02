// FUN_02093e60 - readable. matched: src/arm9/FUN_02093e60.c
/* Advance stage transition ctx to the next area index when slot-1 quest progress permits it. */
#include <psz_msg_ui.h>

void StageTransition_TryAdvance(StageTransitionCtx *ctx)
{
    if (!ctx->triggered &&
        MsgUi_BoolEnum(ctx->curr_area.area_kind == 1) &&
        MsgUi_BoolEnum(ctx->status_bits & 1)) {
        QuestProgressDesc *progress = QuestManager_GetSlot1Progress(QuestManager_GetInstance());

        if (progress &&
            QuestProgress_GetNodeClass(progress, ctx->curr_area.area_index) == 1 &&
            StageTransition_RequestStep(ctx, ctx->curr_area.area_index + 1, 1))
            ctx->triggered = 1;
    }
}
