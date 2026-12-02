// FUN_0208c1cc - readable. matched: src/arm9/FUN_0208c1cc.c
/* Query StagePortal readiness: mode 1 checks active state flag bit 0, mode 0 checks child readiness. */
#include <psz_net.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 StagePortal_QueryState(StagePortal *portal, s32 query_mode)
{
    if (query_mode == 1) {
        s32 active = NET_FLAG_BIT(*portal->state_ptr, STAGE_FLAG_ACTIVE);

        if (active)
            return 1;
        return 0;
    }
    if (query_mode == 0) {
        if (QuestPortalTarget_IsReady(portal->child_obj))
            return 1;
        return 0;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
