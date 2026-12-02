// FUN_020787f0 - readable. matched: src/arm9/FUN_020787f0.c
/* Zero a QuestModeState's flag bytes and invoke the standard mode-state reset helper. */
#include <psz_gameplay_v3.h>

QuestModeState *QuestModeState_InitAndReset(QuestModeState *state)
{
    state->flags_a[0] = 0;
    state->flags_a[1] = 0;
    state->flags_a[2] = 0;
    state->flags_a[3] = 0;
    state->flags_a[4] = 0;
    state->flags_a[5] = 0;
    state->flags_b[2] = 0;
    state->flags_b[3] = 0;
    Gp3_QuestModeStateReset(state);
    return state;
}
