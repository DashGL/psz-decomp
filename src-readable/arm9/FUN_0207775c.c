// FUN_0207775c - readable. matched: src/arm9/FUN_0207775c.c
/* Reset a field object state block to active defaults and clear its trailing word array. */
#include <psz_gameplay_v4.h>

FieldObjState *FieldObjState_Reset(FieldObjState *state)
{
    s32 idx;

    state->active = 1;
    state->flags = 0;
    state->field04 = 0;
    state->field08 = 0;
    state->field0c = 0;
    state->field10 = 0;
    state->field14 = 0;
    state->handle = FIELD_DROP_PARAM_NONE;
    crt_clear(GP4_AS_VOID_PTR(state->clear_words), sizeof(state->clear_words));
    for (idx = 0; idx < FIELD_OBJ_STATE_CLEAR_WORDS; idx++)
        state->clear_words[idx] = 0;
    return state;
}
