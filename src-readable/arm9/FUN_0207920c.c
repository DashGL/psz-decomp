// FUN_0207920c - readable. matched: src/arm9/FUN_0207920c.c
/* Pack 2D screen coordinates into a local pair and spawn a quest HUD toast with default params. */
#include <psz_gameplay_v2.h>

void QuestHud_SpawnToast(s32 hud_ctx, s32 pos_x, s32 pos_y, s32 msg_id, u16 style_id, s32 duration, s32 user_arg)
{
    s32 screen_pos[2];
    screen_pos[0] = pos_x;
    screen_pos[1] = pos_y;
    Gp2_QuestHudSpawnRaw(hud_ctx, screen_pos, msg_id, style_id, duration,
                         QUEST_TOAST_DEFAULT_ARG, QUEST_TOAST_DEFAULT_ARG,
                         QUEST_TOAST_DEFAULT_MODE, user_arg);
}
