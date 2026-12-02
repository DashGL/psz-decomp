// FUN_0205120c - readable. matched: src/arm9/FUN_0205120c.c
/* Validate an in-area room transition or fall back to requesting a full stage transition. */
#include <psz_gameplay_v5.h>

void FieldMissionCtrl_TryEnterRoom(FieldMissionCtrl *ctrl, s32 room_x, s32 room_y)
{
    FieldGameState *game_state = g_FieldGameState;

    if (GP5_ENUM_BOOL(game_state->area_state == 1)) {
        AreaDescWords5 area_desc;
        FieldGameState *state_ref = g_FieldGameState;
        s32 cur_y;
        s32 cur_x;

        area_desc.words[0] = state_ref->area_desc_words[0];
        area_desc.words[1] = state_ref->area_desc_words[1];
        area_desc.words[2] = state_ref->area_desc_words[2];
        area_desc.words[3] = state_ref->area_desc_words[3];
        area_desc.words[4] = state_ref->area_desc_words[4];
        cur_y = game_state->cur_room_y;
        cur_x = game_state->cur_room_x;
        if (GP5_ENUM_BOOL(cur_x == room_x && cur_y == room_y)) {
            if (FieldRoom_ValidateDesc(&area_desc) && !FieldGame_IsRoomCleared(game_state) &&
                FieldGame_IsRoomLocked(game_state)) {
                ctrl->target_room_x = room_x;
                ctrl->target_room_y = room_y;
                return;
            }
            if (ctrl->sub_gate) {
                ctrl->sub_gate->pending_flag = 1;
                return;
            }
        }
    }
    StageCtrl_RequestTransition(StageCtrl_GetInstance(), room_x, room_y, 0, 1);
}
