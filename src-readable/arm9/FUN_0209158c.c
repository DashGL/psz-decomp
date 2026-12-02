// FUN_0209158c - readable. matched: src/arm9/FUN_0209158c.c
/* Map a field scene descriptor into the active prompt action state and return 1 on state transition. */
#include <psz_ui_v6.h>

s32 FieldActionState_UpdateFromDesc(FieldActionState *state, FieldSceneDesc *desc)
{
    s32 category = desc->category;
    s32 sub_kind = desc->sub_kind;
    s32 next_state = state->current_state;
    s32 special_kind = FIELD_ACTION_NONE;
    s32 mode_kind;

    if (UiV6_SceneCheckSpecial(desc, &special_kind)) {
        if (special_kind == 0 || UIV6_TO_U32(special_kind - 4) <= 1u)
            state->special_flag = 1;
        else
            state->special_flag = 0;
    } else
        state->special_flag = 0;
    mode_kind = FIELD_ACTION_NONE;
    if (UiV6_SceneCheckMode(desc, &mode_kind)) {
        if (mode_kind == 0)
            next_state = 0;
        else
            next_state = FIELD_ACTION_NONE;
    } else if (category != state->cached_category || sub_kind != state->cached_sub_kind) {
        if (category == 1 && UIV6_TO_U32(sub_kind) <= 1u)
            next_state = 1;
        else if (category == 1 && sub_kind == 2)
            next_state = 2;
        else if (category == 3 && sub_kind == 0)
            next_state = 3;
        else if (category == 2 && sub_kind == 0)
            next_state = 4;
        else if (category == 5 && sub_kind == 0)
            next_state = 5;
        else if (category == 5 && sub_kind == 3)
            next_state = 6;
        else if (category == 4 && (sub_kind == 0 || sub_kind == 2))
            next_state = 7;
        else if (category == 6 && sub_kind == 2)
            next_state = 8;
        else if (category == 7 && (sub_kind == 0 || sub_kind == 2))
            next_state = 9;
        else if (category == 8 && sub_kind != 4)
            next_state = 10;
        else
            next_state = FIELD_ACTION_NONE;
    }
    if (state->current_state != next_state) {
        state->current_state = next_state;
        state->state_timer = 0;
        return 1;
    }
    return 0;
}
