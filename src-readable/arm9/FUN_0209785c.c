// FUN_0209785c - readable. matched: src/arm9/FUN_0209785c.c
/* Install the mapped action state and packed kind/subkind selector when the action kind is 0..6. */
#include <psz_net_ext.h>

extern u32 g_NpcActionKindTable[];

void NpcActionCtrl_SetActionKind(NpcActionCtrl *ctrl, s8 *kind_pair)
{
    s32 kind_idx = kind_pair[0];

    if (kind_idx >= 0 && kind_idx < NPC_ACTION_KIND_COUNT) {
        u16 packed_sel = kind_idx + 256 * kind_pair[1];

        ctrl->next_state = g_NpcActionKindTable[kind_idx];
        ctrl->next_param = packed_sel;
    }
}
