// FUN_020883c0 - readable. matched: src/arm9/FUN_020883c0.c
/* Project the tracked field or lobby actor's head position into screen-space HUD marker coordinates. */
#include <psz_ui_v4.h>

void ActorHudMarker_ProjectPos(ActorHudMarker *marker)
{
    HudTrackedActor *tracked;
    VecFx32 head_pos;
    s32 proj_x, proj_y, game_state;

    marker->visible = 0;
    if (!marker->enabled)
        return;
    marker->special_state = 0;
    game_state = GameStateManager_GetInstance()->curr_state;
    if (game_state != HUD_MARKER_STATE_LOBBY_A && game_state != HUD_MARKER_STATE_LOBBY_B) {
        tracked = FieldActor_FindPlayer(marker->actor_id);
        if (tracked && tracked->state == HUD_MARKER_ACTOR_STATE_SPECIAL)
            marker->special_state = 1;
    } else
        tracked = LobbyActor_FindById(marker->actor_id);
    if (tracked) {
        head_pos = tracked->pos;
        proj_x = 0;
        proj_y = 0;
        head_pos.y += HUD_MARKER_HEAD_Y_OFFSET;
        if (!Camera_WorldToScreen(&head_pos, &proj_x, &proj_y)) {
            marker->screen_x = ((proj_x - HUD_MARKER_SCREEN_HALF_W) * HUD_MARKER_PROJ_SCALE_X) / HUD_MARKER_SCREEN_HALF_W;
            marker->screen_y = ((proj_y - HUD_MARKER_SCREEN_HALF_H) * HUD_MARKER_PROJ_SCALE_Y) / HUD_MARKER_SCREEN_HALF_H;
            marker->visible = 1;
        }
    }
}
