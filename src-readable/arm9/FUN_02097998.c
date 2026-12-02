// FUN_02097998 - readable. matched: src/arm9/FUN_02097998.c
/* Invoke each active bit's member-function handler on the NPC action controller and clear completed bits. */
#include <psz_net_ext.h>

#ifdef __cplusplus
extern "C" {
extern NpcActionFlagFn g_NpcActionFlagHandlers[NPC_ACTION_FLAG_COUNT];

void NpcActionCtrl_ProcessPendingFlags(NpcActionFlagObjCpp *flag_obj)
{
    for (s32 bit_idx = 0; bit_idx < NPC_ACTION_FLAG_COUNT; bit_idx++) {
        u32 bit_mask = 1 << bit_idx;

        if (flag_obj->pending_mask & bit_mask)
            if (g_NpcActionFlagHandlers[bit_idx])
                if ((flag_obj->*g_NpcActionFlagHandlers[bit_idx])())
                    flag_obj->pending_mask &= ~bit_mask;
    }
}
}
#endif
