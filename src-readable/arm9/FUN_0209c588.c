// FUN_0209c588 - readable. matched: src/arm9/FUN_0209c588.c
/* Zero the 8-byte header and 112-byte body of an NpcCooldownState block. */
#include <psz_net_ext.h>

void NpcCooldownState_Clear(NpcCooldownState *cooldown_state)
{
    MI_CpuFill8(cooldown_state->header, 0, NPC_COOLDOWN_HEAD_BYTES);
    MI_CpuFill8(cooldown_state->body, 0, NPC_COOLDOWN_BODY_BYTES);
}
