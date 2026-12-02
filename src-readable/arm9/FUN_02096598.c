// FUN_02096598 - readable. matched: src/arm9/FUN_02096598.c
/* Zero the 6-byte body and 2 trailing flags of an embedded FieldChatState record. */
#include <psz_net_ext.h>

void FieldChatState_Clear(FieldChatState *state)
{
    MI_CpuFill16(0, state->body, FIELD_CHAT_STATE_FILL_BYTES);
    state->flag_a = 0;
    state->flag_b = 0;
}
